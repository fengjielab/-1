#include "pulse_28.h"

PulseRawData_t pulse_data;

/* ======================== 可调阈值宏定义 ======================== */
#define SAMPLE_RATE          100
#define BASELINE             800

#define PRESSURE_START       30    // mmHg
#define PRESSURE_STEP        20
#define PRESSURE_LEVELS      7     // 7级压力：30,50,...,150
#define SCAN_SAMPLES         500   // 5秒 * 100Hz

#define OPTIMAL_SAMPLES      1500  // 15秒 * 100Hz

#define MIN_VALID_RANGE      40
#define ADC_MAX_LIMIT        2000  // 传感器上限
#define ADC_MIN_LIMIT        200   // 传感器下限
#define MIN_PEAK_AMP         30
#define MIN_PEAK_DIST        50
#define MIN_STABLE_PEAKS     2
#define MAX_INTERVAL_DEV_PCT 25
#define MIN_VALID_PEAK_NUM   5     // 整组最少峰数（心率≥30）
#define MAX_VALID_PEAK_NUM   25    // 整组最多峰数（心率≤150）


static int count_valid_peaks(const uint16_t *raw, int len,
                             int *peak_pos, uint16_t *peak_val, int max_peaks) {
    int cnt = 0;
    int last_peak_pos = -MIN_PEAK_DIST;  // 保证第一个峰不因距离被拒绝
    for (int i = 3; i < len - 3; i++) 
		{
        // 简单局部极大值（5点内）
        if (raw[i] > raw[i-1] && raw[i] > raw[i+1] && raw[i] > raw[i-2] && raw[i] > raw[i+2]) 
				{
            // 峰高判断：高于基线至少MIN_PEAK_AMP
            if ((int16_t)raw[i] - BASELINE < MIN_PEAK_AMP) continue;
            // 间距保护：必须与前一个有效峰保持至少MIN_PEAK_DIST
            if (i - last_peak_pos < MIN_PEAK_DIST) continue;
            // 记录峰
            if (cnt < max_peaks) {
                if (peak_pos) peak_pos[cnt] = i;
                if (peak_val) peak_val[cnt] = raw[i];
            }
            cnt++;
            last_peak_pos = i;
        }
    }
    return cnt;
}
/* ======================== 最长稳定段提取 ======================== */
static int find_best_segment(const int *peaks, int peak_count,
                             int *seg_start, int *seg_end) {
    if (peak_count < MIN_STABLE_PEAKS) return 0;

    int best_len = 0, best_start = 0, best_end = 0;
    int cur_start = 0;

    for (int i = 1; i < peak_count - 1; i++) {
        int interval1 = peaks[i] - peaks[i-1];
        int interval2 = peaks[i+1] - peaks[i];
        if (interval1 == 0) interval1 = 1;
        int dev = (interval1 > interval2) ? (interval1 - interval2) : (interval2 - interval1);
        // 偏差百分比（相对于interval1）
        int pct = dev * 100 / interval1;

        if (pct > MAX_INTERVAL_DEV_PCT) {
            // 出现不稳定点，尝试结束当前段
            int cur_len = (i - 1) - cur_start + 1;  // 当前段峰数，截至 i
            if (cur_len > best_len) {
                best_len = cur_len;
                best_start = cur_start;
                best_end = i - 1 + 1;  // 左闭右开
            }
            cur_start = i;  // 从当前点重新开始新段
        }
    }
    // 处理最后一段
    int cur_len = peak_count - cur_start;
    if (cur_len > best_len) {
        best_len = cur_len;
        best_start = cur_start;
        best_end = peak_count;
    }

    *seg_start = best_start;
    *seg_end = best_end;
    return best_len;
}														 
/* ======================== 单通道特征提取（纯整数） ======================== */
static int extract_channel_feature(const uint16_t *raw, uint16_t *amp_out) {

    if (!raw) return 0;
		
    // 2. 整组范围检查
    int16_t minv = raw[0], maxv = raw[0];
    for (int i = 1; i < 500; i++) {
        if (raw[i] < minv) minv = raw[i];
        if (raw[i] > maxv) maxv = raw[i];
    }
    if ((maxv - minv) < MIN_VALID_RANGE) return 0;
    if (maxv > ADC_MAX_LIMIT || minv < ADC_MIN_LIMIT) return 0;

    // 3. 检测有效峰
    int peaks[30];
    uint16_t peak_vals[30];
    int total_peaks = count_valid_peaks(raw, 500, peaks, peak_vals, 30);
    if (total_peaks < MIN_VALID_PEAK_NUM || total_peaks > MAX_VALID_PEAK_NUM)
        return 0;

    // 4. 提取最长稳定搏动段
    int seg_start = 0, seg_end = 0;
    int stable_cnt = find_best_segment(peaks, total_peaks, &seg_start, &seg_end);
    if (stable_cnt < MIN_STABLE_PEAKS) return 0;

	  *amp_out = (uint16_t)(maxv - 800);
    return 1;

}

/**
 * 分析单指7级压力扫描数据，找出最佳压力级别
 * @param scan_data  7×500 原始ADC数据
 * @param best_level 输出最佳压力级别索引（0~6）
 * @param best_amp   输出该级别下的平均搏动幅值
 * @return 1 成功找到有效压力；0 所有级别均无效
 */
static int find_best_pressure_level(const uint16_t scan_data[PRESSURE_LEVELS][SCAN_SAMPLES],
                                    uint8_t *best_level, uint16_t *best_amp) {
    uint8_t valid_flags[PRESSURE_LEVELS] = {0};
    uint16_t amplitudes[PRESSURE_LEVELS] = {0};
    uint16_t max_amp = 0;
    int8_t max_idx = -1;

    for (int lvl = 0; lvl < PRESSURE_LEVELS; lvl++) 
		{
        uint16_t amp;
        if (extract_channel_feature(scan_data[lvl], &amp)) 
		    {
            valid_flags[lvl] = 1;
            amplitudes[lvl] = amp;
            if (amp > max_amp) 
			      {
                max_amp = amp;
                max_idx = lvl;
            }
        }
    }

    if (max_idx < 0) {
        *best_level = 0;
        *best_amp = 0;
        return 0;  // 无有效压力
    }

    *best_level = max_idx;
    *best_amp = amplitudes[max_idx];
    return 1;
}																	

/**
 * 确定三指最佳取脉压力，并采集15秒最佳数据
 * 调用前需确保 scan_data_1/2/3 已被填充（硬件已完成7级压力扫描）
 * 采集部分需用户根据硬件实现，这里用伪代码示意
 */
void DetermineBestPressureAndCapture(PulseRawData_t *pulse,uint16_t *best_cun_pre,uint16_t *best_guan_pre,uint16_t *best_chi_pre,
	                                   uint16_t *best_cun_pre_num,uint16_t *best_guan_pre_num,uint16_t *best_chi_pre_num) 
{
    uint8_t best_idx[3];        // 0:寸, 1:关, 2:尺
    uint16_t best_amp[3];
    

    // 对三根手指分别分析扫描数据
    find_best_pressure_level(pulse->scan_data_1, &best_idx[0], &best_amp[0]);
    find_best_pressure_level(pulse->scan_data_2, &best_idx[1], &best_amp[1]);
    find_best_pressure_level(pulse->scan_data_3, &best_idx[2], &best_amp[2]);

    // 计算实际压力值（mmHg）
    for (int i = 0; i < 3; i++) {
        pulse_data.best_pressure[i] = PRESSURE_START + best_idx[i] * PRESSURE_STEP;
    }
		
		*best_cun_pre = pulse_data.best_pressure[0];
		*best_guan_pre = pulse_data.best_pressure[1];
		*best_chi_pre = pulse_data.best_pressure[2];

		*best_cun_pre_num = best_idx[0];
		*best_guan_pre_num = best_idx[1];
		*best_chi_pre_num = best_idx[2];
		
		printf("best_idx  %d    %d    %d\r\n",best_idx[0],best_idx[1],best_idx[2]);
		printf("best_amp  %d    %d    %d\r\n",best_amp[0],best_amp[1],best_amp[2]);
		printf("best_pressure  %d    %d    %d\r\n",pulse_data.best_pressure[0],pulse_data.best_pressure[1],pulse_data.best_pressure[2]);
}

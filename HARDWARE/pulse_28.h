#ifndef __PULSE_28_H
#define __PULSE_28_H
#include "include.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>


//*******************************************************************************************************//
// 原始波形数据（采集后存入这里）
typedef struct {
    // 
//    uint16_t sensor_1_data[1000];
//    uint16_t sensor_2_data[1000];
//    uint16_t sensor_3_data[1000];

    uint16_t scan_data_1[7][500];	
    uint16_t scan_data_2[7][500];	
    uint16_t scan_data_3[7][500];	

    uint16_t best_pressure[3];
	
} PulseRawData_t;
extern PulseRawData_t pulse_data;  // 存入你采集的浮/中/沉 各1000点
//*******************************************************************************************************//
#define Find_Pre    20

#define Scan_Pre    30

void DetermineBestPressureAndCapture(PulseRawData_t *pulse,uint16_t *best_cun_pre,uint16_t *best_guan_pre,uint16_t *best_chi_pre,
	                                   uint16_t *best_cun_pre_num,uint16_t *best_guan_pre_num,uint16_t *best_chi_pre_num);
#endif


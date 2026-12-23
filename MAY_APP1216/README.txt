0x08000000  Bootloader   32KB   上电先跑, 负责收固件 / 校验 / 跳转
0x08008000  APP_A        80KB   当前程序
0x0801C000  APP_B        80KB   新固件写这里
0x0803E000  标志区              Need_Upgrade / Upgrade_Block / Function_Block
```

**双区思路**：升级只写"不活跃的那个区"（跑 A 写 B，跑 B 写 A），写完校验通过才切换。中途断电/异常，旧区完好，自动按旧程序跑。

A区LED1快闪，B区LED1慢闪。

merge_hex.py用法
python merge_hex.py CommonBoot.hex appA_V0102.hex merged.hex
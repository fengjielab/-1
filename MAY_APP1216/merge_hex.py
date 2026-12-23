#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
合并 bootloader.hex 和 app.hex (两个地址不重叠, 按记录拼接)
用法: python merge_hex.py <bootloader.hex> <app.hex> <output.hex>
例:   python merge_hex.py CommonBoot.hex appA.hex merged.hex
"""
import sys


def keep(lines):
    """保留数据记录, 去掉空行和 EOF(类型01)"""
    out = []
    for ln in lines:
        ln = ln.strip()
        if not ln.startswith(':'):
            continue
        if int(ln[7:9], 16) == 0x01:   # 文件结束 EOF
            continue
        out.append(ln)
    return out


def main():
    if len(sys.argv) < 4:
        print('用法: python merge_hex.py <bootloader.hex> <app.hex> <output.hex>')
        print('例:   python merge_hex.py CommonBoot.hex appA.hex merged.hex')
        return

    boot = open(sys.argv[1], encoding='utf-8', errors='ignore').read().splitlines()
    app = open(sys.argv[2], encoding='utf-8', errors='ignore').read().splitlines()

    merged = keep(boot) + keep(app) + [':00000001FF']
    open(sys.argv[3], 'w', encoding='utf-8').write('\r\n'.join(merged) + '\r\n')

    print(f'合并完成: {sys.argv[3]}')
    print(f'  bootloader {len(keep(boot))} 条记录 + app {len(keep(app))} 条记录')


if __name__ == '__main__':
    main()

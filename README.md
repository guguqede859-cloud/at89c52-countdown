# AT89C52 数码管倒计时

这是一个基于 Keil uVision4 和 Proteus 的 AT89C52 单片机仿真项目，用数码管实现 123 到 000 的倒计时。

## 功能

- 上电后数码管显示 `123`
- 按下 `K1` 后开始倒计时
- 倒计时速度为 `0.1s`
- 倒计时过程中按下 `K2` 暂停，再次按下 `K2` 继续
- 倒计时到 `000` 后蜂鸣器响起

## 目录

```text
.
├── keil
│   ├── main.c
│   ├── main1.c
│   ├── STARTUP.A51
│   ├── project.uvproj
│   ├── project.uvopt
│   └── project.hex
└── proteus
    └── ex5.pdsprj
```

## 引脚说明

| 功能 | 单片机引脚 |
| --- | --- |
| 蜂鸣器 | P1.5 |
| K1 启动按键 | P3.3 |
| 数码管位选 | P2.0 - P2.3 |
| 数码管段选 | P0 |

## 使用方法

1. 使用 Keil uVision4 打开 `keil/project.uvproj`
2. 编译生成 `project.hex`
3. 使用 Proteus 打开 `proteus/ex5.pdsprj`
4. 确认 AT89C52 加载的程序文件为 `keil/project.hex`
5. 运行仿真并通过 `K1`、`K2` 测试倒计时功能


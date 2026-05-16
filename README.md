# WS2812 PWM+DMA Driver & Configurator

这是一个基于 STM32 PWM + DMA 的 WS2812 驱动项目，附带一个现代化的 Web 配置生成器。

## 项目结构

```
.
├── PWM_DMA_WS2812
│   └── BSP
│       ├── KEY
│       │   ├── key.c    # 按键驱动实现 (KEY1/KEY2)
│       │   └── key.h
│       └── WS2812
│           ├── ws2812.c # WS2812 PWM+DMA 核心驱动
│           └── ws2812.h
├── web                  # Web 配置生成器 (前端)
│   ├── index.html
│   ├── script.js
│   └── style.css
├── docker-compose.yml   # Docker 启动配置
├── prompt.md            # 需求 Prompt
└── README.md            # 本文档
```

## 功能说明

### 1. 嵌入式驱动 (Firmware Driver)
- **WS2812**: 使用 PWM + DMA 方式驱动，高效且不占用 CPU。
- **按键控制**:
    - **KEY1 (PB5)**: 调整灯光亮度。
    - **KEY2 (PB4)**: 切换灯光模式。

### 2. Web 配置生成器 (Web Configurator)
- 提供图形化界面配置 LED 数量、引脚、定时器等参数。
- 自动生成适配该驱动的 `ws2812.h` 代码片段。
- 具备输入验证和防错机制。

## How to Run (Docker)

本项目使用 Docker 一键启动 Web 配置工具。

1. 确保已安装 Docker 和 Docker Compose。
2. 在项目根目录下运行：
   ```bash
   docker compose up -d
   ```
3. 启动成功后，访问：
   [http://localhost:8080](http://localhost:8080)

## Services

- **Web Configurator**: http://localhost:8080

## Verification

### 验证 Web 配置工具
1. 打开浏览器访问 `http://localhost:8080`。
2. 在表单中输入 LED 数量 (e.g. 16)。
3. 选择定时器和引脚。
4. 点击“生成代码”，确认下方生成了对应的 C 代码。
5. 尝试输入非法数值（如负数），确认会出现红色错误提示。

### 验证驱动代码
- 检查 `PWM_DMA_WS2812/BSP/WS2812/ws2812.c` 中是否包含 `HAL_TIM_PWM_Start_DMA` 调用。
- 检查 `PWM_DMA_WS2812/BSP/KEY/key.c` 中是否实现了 PB4/PB5 的检测逻辑。
- 检查 `PWM_DMA_WS2812/app.c` 中是否包含业务逻辑 (Mode/Brightness)。

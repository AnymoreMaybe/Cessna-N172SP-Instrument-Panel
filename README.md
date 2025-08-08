# N172SP

#### 介绍
Cessna 172 SP Mechanical Instruments

### 代码与目录总览

```text
.
├─ ADF/            # 模块：ADF（含单文件 singleADF.cpp 与项目文件）
├─ AI/             # 模块：AI
├─ AM/             # 模块：AM
├─ AT/             # 模块：AT
├─ CNM/            # 模块：CNM
├─ FUI/            # 模块：FUI
├─ HI/             # 模块：HI
├─ OTP/            # 模块：OTP
├─ PHI/            # 模块：PHI
├─ TC/             # 模块：TC
├─ TFF/            # 模块：TFF
├─ VBT/            # 模块：VBT
├─ VOR1/           # 模块：VOR1（含 singleVOR1.cpp）
├─ VOR2/           # 模块：VOR2（含 singleVOR2.cpp）
├─ VS/             # 模块：VS
├─ Resouces/       # 资源（工程资源与图标等）
├─ SourceCode/
│  ├─ include/
│  │  ├─ Instruments/
│  │  │  ├─ AirspeedIndicator.h
│  │  │  ├─ Altimeter.h
│  │  │  ├─ AttitudeIndicator.h
│  │  │  ├─ HeadingIndicator.h
│  │  │  ├─ TurnCoordinator.h
│  │  │  └─ VerticalSpeedIndicator.h
│  │  ├─ HomePage/
│  │  ├─ NewWindow/
│  │  ├─ Thread/
│  │  ├─ xplaneConnect/
│  │  └─ Others/
│  └─ src/
│     ├─ Instruments/
│     │  ├─ AirspeedIndicator.cpp
│     │  ├─ Altimeter.cpp
│     │  ├─ AttitudeIndicator.cpp
│     │  ├─ HeadingIndicator.cpp
│     │  ├─ TurnCoordinator.cpp
│     │  └─ VerticalSpeedIndicator.cpp
│     ├─ HomePage/
│     ├─ NewWindow/
│     ├─ Thread/
│     ├─ xplaneConnect/
│     └─ Others/
├─ N172SP.sln            # 解决方案文件（Visual Studio）
├─ N172SP.vcxproj        # 主工程
├─ N172SP.slnLaunch      # 启动配置
├─ .gitattributes
├─ .gitignore
└─ README.md
```

### 模块清单（顶层目录）
- ADF, AI, AM, AT, CNM, FUI, HI, OTP, PHI, TC, TFF, VBT, VOR1, VOR2, VS：每个目录包含对应模块的 `.vcxproj` 工程文件与示例/独立运行的 `*.cpp` 文件。

### 源码组织（SourceCode）
- `include/`：头文件，按功能域分目录，如 `Instruments/`、`Thread/`、`xplaneConnect/`。
- `src/`：实现文件，结构与 `include/` 对应；`Instruments/` 下包含各仪表实现：空速、高度、姿态、航向、转弯、垂速。

### 资源与工程
- `Resouces/`：工程资源（图标、rc、aps、resource.h 等）。
- `N172SP.sln` 与若干 `*.vcxproj`：使用 Visual Studio 打开解决方案进行构建与调试。

### 说明
- 本 README 仅同步当前仓库的实际文件结构，未对目录进行移动或重命名。
- 后续如需引入更清晰的分层（如 `docs/`、`configs/`、`tests/` 等），可在不影响现有工程的前提下逐步补充。
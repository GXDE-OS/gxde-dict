# GXDE 词典

一款 GXDE 平台下的词典与翻译工具，界面基于 Qt Quick 与 [GXTK7](https://github.com/GXDE-OS/GXTK7)
（`qml6-module-qtquick-controls-gxde`），使用有道词典 API 与 `gxde-daemon` 的本地翻译/朗读服务。
内容版权归网易有道公司所有。

## 编译依赖

Debian / GXDE:

```sh
sudo apt install g++ cmake qt6-base-dev qt6-declarative-dev \
    qml6-module-qtquick-controls-gxde qml6-module-qtquick \
    qml6-module-qtquick-layouts qml6-module-qtquick-window \
    qml6-module-qtcore qt6-multimedia-dev libxtst-dev pkg-config
```

Arch / GXDE: `gxtk7 qt6-base qt6-declarative qt6-multimedia libx11 libxtst`。

## 编译与运行

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/gxde-dict
```

并使用 `cmake --install build` 安装。

## 功能

- 词典：查词、联想建议、英/美发音、每日一句（本地图片缓存）
- 翻译：多目标语言的整句翻译（`Ctrl+Return`）
- 划词翻译：在 X11 下选中文本后点击浮窗图标查询；窗口菜单可开关划词与托盘
- 主题：跟随 GXTK7 的 `GxdeTheme`，可在标题栏菜单切换明暗

## License

Copyright © 2018 Unshun White(Rekols)

This project is licensed under WTFPL(Do What The Fuck You Want To Public License).

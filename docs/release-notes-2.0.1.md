# Gallery-v2.0.1

> 发布时间 2026-12-28 ｜ 自 1.0.9 以来 31 次提交

---

## ♻ 控件重构

- **移除 `FluMenu` / `FluRoundMenu` / `FluMenuBar`**：菜单统一收敛到属性化绘制的 `FluPMenu` / `FluPMenuBar`（`FluIndicatorRoundMenu` 保留）
- `FluPMenuStyle` 不再吞掉非菜单控件元素；继承共享样式不进入 popup 对象树
- 标准菜单主题图标映射为 Fluent 字形；菜单暗色主题边框色统一
- `FluRoundMenu` 在锚点下方放不下时自动翻转到上方弹出

## 🐞 稳定性修复

- `FluScrollBar` / `FluStackedLayout`：静止时禁用淡出效果，避免 painter 重入
- SVG pixmap 渲染加固；hyperlink QSS 清理（atomOneDark 去掉 pointing hand 光标）
- macOS 构建不再链接已移除的 AGL framework
- 导航视图 out-of-line 定义去掉 inline，消除 ODR 隐患

## 🐍 Python 绑定

- `controls` / `utils` 拆分为带类型标注的子包，`py.typed` 随包发布
- 生成 stub 注入 C++ 头解析出的类型信息；子包导出可静态分析
- 包层测试替代裸扩展测试；生成包装器列表与控件头文件同步

## 🧰 工程

- 配置层拆分 `FluConfigStore`，配置位置可注入
- `LOG_*` 宏内置 noquote，调用点保持整洁
- `.gitignore` 忽略 `.lite-harness` 工作目录；VSCode 解析 bindings 包层

## 📝 文档

- README / PySide6 绑定指南 / i18n 命令与项目结构对齐当前代码树（Qt 6.9.0）

## 🏷 版本

- 版本号同步至 2.0.1：CMake `project(VERSION)`、Gallery 设置页版本标签（`FluSettingPage` → `FluSettingsVersionBox`）、i18n 翻译条目

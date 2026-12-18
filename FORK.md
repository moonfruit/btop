# moonfruit/btop

`moonfruit` 是默认分支，基于 [btop 正式发布版](https://github.com/aristocratos/btop/releases/latest) 维护。上游 `main` 不参与发版。

## 磁盘过滤

`disks_filter` 匹配完整挂载路径。多个模式用空格分隔，任意一个命中即显示。在开头加 `exclude=` 可排除所有命中的挂载点。

- `?` 匹配一个 UTF-8 字符，`*` 匹配零个或多个字符，两者都不跨越 `/`。
- `**` 可以跨越 `/`。`/mnt/**/data` 同时匹配 `/mnt/data` 和 `/mnt/a/b/data`。

显示根分区、`/Volumes` 下的直接挂载点和任意层级的 `disk1`、`disk2` 等单字符后缀挂载点。

```ini
disks_filter = "/ /Volumes/* /mnt/**/disk?"
```

隐藏 macOS 系统卷及其子挂载点。

```ini
disks_filter = "exclude=/System/Volumes/**"
```

## 发布

[Fork Release](https://github.com/moonfruit/btop/actions/workflows/fork-release.yml) 仅支持手动触发。在 GitHub Actions 中选择 `moonfruit` 分支并点击 **Run workflow**。工作流会检查官方最新正式 Release，发现新版本时合并对应 tag，保留本分支的 `.github/workflows`。Linux 构建和测试通过后，分支和源码 tag 一起推送。

- 首版为 `v1.4.8-moonfruit`，上游升级后从 `v1.4.9-moonfruit` 重新开始。
- 同版有新提交时，依次生成 `.1`、`.2`。已发布的提交不会重复打标。
- 遇到源码冲突时，工作流会停止。手动合并对应的官方 tag，保留合并提交，解决冲突后推送到 `moonfruit` 并重新运行工作流。

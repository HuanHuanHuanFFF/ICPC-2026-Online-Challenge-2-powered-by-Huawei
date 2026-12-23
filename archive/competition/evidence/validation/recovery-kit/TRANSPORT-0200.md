# 恢复包运输说明

原 4,094,734 字节归档以两个二进制分卷原样存放；从仓库根执行下列命令重组后，再按 [RECOVERY-0200.zh.md](RECOVERY-0200.zh.md) 核验和提取。各分卷不是独立压缩包。

```sh
sha256sum -c evidence/validation/recovery-kit/TRANSPORT-0200.sha256
cat evidence/validation/recovery-kit/combined-source-and-evidence-0200.tar.gz.part01 evidence/validation/recovery-kit/combined-source-and-evidence-0200.tar.gz.part02 > evidence/validation/recovery-kit/combined-source-and-evidence-0200.tar.gz
sha256sum -c evidence/validation/recovery-kit/REMOTE-PRIORITY-0200.sha256
```

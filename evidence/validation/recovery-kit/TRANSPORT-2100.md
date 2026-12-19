# 恢复包运输说明

原 7,729,394 字节归档以四个二进制分卷原样存放；从仓库根执行下列命令重组后，再按 [RECOVERY-2100.zh.md](RECOVERY-2100.zh.md) 核验和提取。各分卷不是独立压缩包。

```sh
sha256sum -c evidence/validation/recovery-kit/TRANSPORT-2100.sha256
cat evidence/validation/recovery-kit/combined-source-and-evidence-2100.tar.gz.part01 evidence/validation/recovery-kit/combined-source-and-evidence-2100.tar.gz.part02 evidence/validation/recovery-kit/combined-source-and-evidence-2100.tar.gz.part03 evidence/validation/recovery-kit/combined-source-and-evidence-2100.tar.gz.part04 > evidence/validation/recovery-kit/combined-source-and-evidence-2100.tar.gz
sha256sum -c evidence/validation/recovery-kit/REMOTE-PRIORITY-2100.sha256
```

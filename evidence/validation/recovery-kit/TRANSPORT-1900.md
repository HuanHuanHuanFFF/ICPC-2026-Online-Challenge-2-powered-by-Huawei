# 恢复包运输说明

原 5,989,757 字节归档以三个二进制分卷原样存放；从仓库根执行下列命令重组后，再按 [RECOVERY-1900.zh.md](RECOVERY-1900.zh.md) 核验和提取。各分卷不是独立压缩包。

```sh
sha256sum -c evidence/validation/recovery-kit/TRANSPORT-1900.sha256
cat evidence/validation/recovery-kit/combined-source-and-evidence-1900.tar.gz.part01 evidence/validation/recovery-kit/combined-source-and-evidence-1900.tar.gz.part02 evidence/validation/recovery-kit/combined-source-and-evidence-1900.tar.gz.part03 > evidence/validation/recovery-kit/combined-source-and-evidence-1900.tar.gz
sha256sum -c evidence/validation/recovery-kit/REMOTE-PRIORITY-1900.sha256
```

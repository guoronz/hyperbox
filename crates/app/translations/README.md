# Translations

`hyperbox_zh_CN.ts` is the Simplified Chinese translation of every `qsTr()` string in
`crates/app/qml` and `crates/ui`. It installs itself at startup when the system language
is Chinese (`cpp/translator.cpp`); `HYPERBOX_LANGUAGE=zh_CN` forces it, `=en` disables it.

The compiled `hyperbox_zh_CN.qm` is committed base64-encoded as
`hyperbox_zh_CN.qm.b64` and decoded by `build.rs` into a Qt resource, so building needs
no Qt Linguist tools.

Regenerate after changing strings or translations:

```sh
lupdate -recursive crates/app/qml crates/ui -ts crates/app/translations/hyperbox_zh_CN.ts
# translate new entries in the .ts, then:
lrelease crates/app/translations/hyperbox_zh_CN.ts -qm /tmp/hyperbox_zh_CN.qm
base64 -w 76 /tmp/hyperbox_zh_CN.qm > crates/app/translations/hyperbox_zh_CN.qm.b64
```

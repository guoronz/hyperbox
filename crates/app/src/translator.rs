//! Interface language: the Simplified Chinese translation (`translations/hyperbox_zh_CN.ts`,
//! compiled to a `.qm` embedded as a Qt resource) installs itself when the system language is
//! Chinese. `HYPERBOX_LANGUAGE=zh_CN` forces it and `=en` disables it.

#[cxx_qt::bridge]
pub mod ffi {
    unsafe extern "C++" {
        include!("translator.h");
        /// Installs the Chinese translator for a Chinese system language. Call after the
        /// QGuiApplication exists and before the QML engine loads.
        fn hyperbox_app_install_translator();
    }
}

/// Installs the interface translation for the system language.
pub fn install() {
    ffi::hyperbox_app_install_translator();
}

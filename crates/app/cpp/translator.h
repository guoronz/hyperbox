#pragma once

// Installs the Simplified Chinese translation when the system language is Chinese
// (HYPERBOX_LANGUAGE=zh_CN forces it, =en disables it). Call after the QGuiApplication
// exists and before the QML engine loads, so every qsTr() resolves through it.
// Other languages keep the English source strings.
void hyperbox_app_install_translator();

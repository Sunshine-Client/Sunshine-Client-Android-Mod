#pragma once

#include <jni.h>

namespace sunshineclient::launcher {

void initializeOverlayBridge(JavaVM* vm);
void setFreelookOverlayVisible(bool visible);
void setFreelookOverlayOpacity(float opacity);
void resetFreelookOverlay();
void pollOverlayBridge();

}

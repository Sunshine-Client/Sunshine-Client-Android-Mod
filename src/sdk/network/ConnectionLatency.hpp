#pragma once

namespace sunshineclient::sdk::connectionLatency {

void initialize();
void setSampling(bool enabled);
int currentPing();

}

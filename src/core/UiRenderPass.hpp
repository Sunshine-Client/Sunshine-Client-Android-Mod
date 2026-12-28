#pragma once

namespace sunshineclient::core::uirender {

using Callback = void (*)(void*, void*);
bool subscribe(Callback callback);

}

#pragma once

#if defined(__GNUC__) || defined(__clang__)
#define SUNSHINECLIENT_API __attribute__((visibility("default")))
#else
#define SUNSHINECLIENT_API
#endif

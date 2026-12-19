#pragma once

#include <string>

#include "netbridge/common/status.h"

namespace netbridge::transport {

/// Small helper that maps transport error codes to stable, human-readable
/// messages. Real transports (TLS 1.3, Noise) will populate this mapping.
std::string describeError(int errorCode);

}  // namespace netbridge::transport

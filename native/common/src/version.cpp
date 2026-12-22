#include "netbridge/common/version.h"

#ifndef NETBRIDGE_VERSION
#error "NETBRIDGE_VERSION must be defined by the build system"
#endif

namespace netbridge::common {

std::string version() {
    return std::string{NETBRIDGE_VERSION};
}

}  // namespace netbridge::common

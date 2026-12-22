#include "netbridge/transport/transport_errors.h"

namespace netbridge::transport {

std::string describeError(int errorCode) {
    switch (errorCode) {
        case 0:
            return "ok";
        case 1:
            return "connection refused";
        case 2:
            return "connection timed out";
        case 3:
            return "peer closed connection";
        case 4:
            return "transport is not authorised";
        default:
            return "unknown transport error";
    }
}

}  // namespace netbridge::transport

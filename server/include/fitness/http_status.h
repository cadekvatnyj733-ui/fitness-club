#pragma once
#include "fitness/errors.h"

namespace fitness {
inline int httpStatusFor(const DomainError& error) {
    if (dynamic_cast<const ValidationError*>(&error)) return 400;
    if (dynamic_cast<const NotFoundError*>(&error)) return 404;
    if (dynamic_cast<const ConflictError*>(&error)) return 409;
    return 400;
}
}

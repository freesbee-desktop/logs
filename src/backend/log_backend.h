#pragma once

#include "log_types.h"
#include <memory>

namespace freesbee::logs {

class LogBackend {
public:
    virtual ~LogBackend() = default;
    virtual LogSnapshot query() = 0;
    virtual bool isDemo() const { return false; }
};

std::unique_ptr<LogBackend> createLogBackend(bool demoMode, bool demoRestricted);

} // namespace freesbee::logs

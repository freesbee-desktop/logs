#pragma once

#include "backend/log_backend.h"

namespace freesbee::logs {

class DemoBackend final : public LogBackend {
public:
    explicit DemoBackend(bool authRestricted = false);
    LogSnapshot query() override;
    bool isDemo() const override { return true; }

private:
    bool m_authRestricted = false;
};

} // namespace freesbee::logs

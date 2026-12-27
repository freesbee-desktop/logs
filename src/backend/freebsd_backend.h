#pragma once

#include "backend/log_backend.h"

namespace freesbee::logs {

class FreeBsdBackend final : public LogBackend {
public:
    LogSnapshot query() override;
};

} // namespace freesbee::logs

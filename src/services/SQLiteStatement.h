#pragma once

#include <memory>
#include <sqlite3.h>

struct StatementDeleter {

    void operator()(sqlite3_stmt *stmt) const noexcept {

        sqlite3_finalize(stmt);
    }

};

using StatementPtr = std::unique_ptr<sqlite3_stmt, StatementDeleter>;
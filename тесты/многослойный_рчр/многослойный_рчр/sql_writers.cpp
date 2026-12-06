# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "functions.h"
# include "parsers.h"
# include "maths.h"





bool copyDatabase(const std::string& srcPath, const std::string& dstPath) {
    sqlite3* src = nullptr;
    sqlite3* dst = nullptr;
    sqlite3_backup* backup = nullptr;
    bool ok = false;

    do {
        if (sqlite3_open_v2(srcPath.c_str(), &src,
            SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
            std::cerr << "open src: " << sqlite3_errmsg(src) << "\n";
            break;
        }
        if (sqlite3_open_v2(dstPath.c_str(), &dst,
            SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE,
            nullptr) != SQLITE_OK) {
            std::cerr << "open dst: " << sqlite3_errmsg(dst) << "\n";
            break;
        }

        backup = sqlite3_backup_init(dst, "main", src, "main");
        if (!backup) {
            std::cerr << "backup_init: " << sqlite3_errmsg(dst) << "\n";
            break;
        }

        int rc;
        do {
            rc = sqlite3_backup_step(backup, 100); // шаг 100 страниц; -1 = за один раз
            if (rc == SQLITE_BUSY || rc == SQLITE_LOCKED)
                sqlite3_sleep(50);
        } while (rc == SQLITE_OK || rc == SQLITE_BUSY || rc == SQLITE_LOCKED);

        if (rc != SQLITE_DONE) {
            std::cerr << "backup_step: " << sqlite3_errmsg(dst) << "\n";
            break;
        }
        ok = true;
    } while (false);

    if (backup) sqlite3_backup_finish(backup);
    if (dst)    sqlite3_close(dst);
    if (src)    sqlite3_close(src);
    return ok;
}





void update_table(sqlite3* db, int matrix_id, int row_num, int col_num, float value) {
    if (!db) throw std::invalid_argument("db is null");

    // UPDATE "<table>" SET "<column>" = ? WHERE "row_num" = ?;
    const std::string sql =
        "UPDATE m_" + to_string(matrix_id) +
        " SET col_" + to_string(col_num) + " = ? " +
        " WHERE row_num = ?;";

    sqlite3_stmt* stmt = nullptr;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        throw std::runtime_error(std::string("sqlite3_prepare_v2: ") +
            sqlite3_errmsg(db));
    }

    // Привязываем параметры
    sqlite3_bind_double(stmt, 1, value);
    sqlite3_bind_int64(stmt, 2, row_num);

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        std::string err = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error("sqlite3_step: " + err);
    }

    sqlite3_finalize(stmt);
}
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





void update_table(string db_name, int matrix_id, int row_num, int col_num, float value) {
    sqlite3* db;
    db_name = "data/" + db_name + ".db";
    int rc = sqlite3_open(db_name.c_str(), &db);
    if (rc != SQLITE_OK) {
        sqlite3_close(db);
        throw "Cannot open database";
    }

    if (!db) throw invalid_argument("db is null");

    // UPDATE "<table>" SET "<column>" = ? WHERE "row_num" = ?;
    char sql[200];
    char* err_msg = 0;

    if (col_num >= 0) {
        sprintf(sql, "UPDATE m_%i SET col_%i = %f WHERE row_num = %i;\n", matrix_id, col_num, value, row_num);
    }
    else {
        sprintf(sql, "UPDATE m_%i SET b = %f WHERE row_num = %i;\n", matrix_id, value, row_num);
    }
    
    rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK)
    {
        printf("SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        throw "Cannot run querry";
    }

    sqlite3_close(db);
}
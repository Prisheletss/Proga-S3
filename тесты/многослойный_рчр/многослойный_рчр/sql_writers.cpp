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





void save_all_WB(tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>* all_WB) {
    sqlite3* db = nullptr;
    int rc = sqlite3_open("data/network.db", &db);
    if (rc != SQLITE_OK) {
        string err = db ? sqlite3_errmsg(db) : "unknown";
        if (db) sqlite3_close(db);
        throw runtime_error("save_all_WB: cannot open network.db: " + err);
    }

    // Одна транзакция на всё сохранение.
    char* err_msg = nullptr;
    rc = sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        string err = err_msg ? err_msg : "unknown";
        sqlite3_free(err_msg);
        sqlite3_close(db);
        throw runtime_error("save_all_WB: BEGIN failed: " + err);
    }

    const int n = get<0>(*all_WB).size();

    for (int id = 0; id < n; ++id) {
        const int size_y = get<0>(*all_WB)[id].rows();
        const int size_x = get<0>(*all_WB)[id].cols();

        // UPDATE m_<id> SET col_1=?, col_2=?, ..., col_<size_x>=?, b=? WHERE row_num=?;
        string sql = "UPDATE m_" + to_string(id) + " SET ";
        for (int j = 0; j < size_x; ++j) {
            sql += "col_" + to_string(j) + "=?";
            sql += (j < size_x-1) ? ", " : ", ";
        }
        sql += "b=? WHERE row_num=?;";

        sqlite3_stmt* stmt = nullptr;
        if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
            string err = sqlite3_errmsg(db);
            sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
            sqlite3_close(db);
            throw runtime_error(
                "save_all_WB: prepare for m_" + to_string(id) + " failed: " + err);
        }

        for (int y = 0; y < size_y; ++y) {
            // Веса: параметры 1..size_x
            for (int j = 0; j < size_x; ++j) {
                sqlite3_bind_double(stmt, j, get<0>(*all_WB)[id](y, j));
            }
            // Bias: параметр size_x + 1
            sqlite3_bind_double(stmt, size_x + 1, get<1>(*all_WB)[id](y));
            // row_num: параметр size_x + 2. В исходном update_table использовался y (0-based).
            sqlite3_bind_int(stmt, size_x + 2, y);

            if (sqlite3_step(stmt) != SQLITE_DONE) {
                string err = sqlite3_errmsg(db);
                sqlite3_finalize(stmt);
                sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
                sqlite3_close(db);
                throw runtime_error(
                    "save_all_WB: update m_" + to_string(id) +
                    ", row " + to_string(y) + " failed: " + err);
            }

            sqlite3_reset(stmt);
            sqlite3_clear_bindings(stmt);
        }

        sqlite3_finalize(stmt);
    }

    rc = sqlite3_exec(db, "COMMIT;", nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        string err = err_msg ? err_msg : "unknown";
        sqlite3_free(err_msg);
        sqlite3_close(db);
        throw runtime_error("save_all_WB: COMMIT failed: " + err);
    }

    sqlite3_close(db);
}





void save_history(Eigen::VectorXf result, Eigen::VectorXf target, float c) {
    sqlite3* db;
    int rc = sqlite3_open("data/history.db", &db);
    if (rc != SQLITE_OK) {
        sqlite3_close(db);
        throw "Cannot open database";
    }

    if (!db) throw invalid_argument("db is null");


    /* 
    INSERT (w_1_11, w_1_7_14, w_2_11, w_2_27_18, w_3_11, w_3_6_6, 
            b_1_1, b_1_12, b_2_1, b_2_28, b_3_1, b_3_6,
            cost, word, part, real_part)
    */
    char sql[1024];
    char* err_msg = 0;

    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        all_WB = get_all_WB();

    int predict, part, is_correct;
    predict = best_ans_index(result);
    part = best_ans_index(target);

    if (predict == part) { is_correct = 1; }
    else { is_correct = 0; }

    
    sprintf(sql, "INSERT INTO history VALUES (%f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %i);\n",
        get<0>(all_WB)[0](0, 0), get<0>(all_WB)[0](6, 13),
        get<0>(all_WB)[1](0, 0), get<0>(all_WB)[1](26, 18),
        get<0>(all_WB)[2](0, 0), get<0>(all_WB)[2](6, 6),
        get<1>(all_WB)[0](0), get<1>(all_WB)[0](12),
        get<1>(all_WB)[1](0), get<1>(all_WB)[1](28),
        get<1>(all_WB)[2](0), get<1>(all_WB)[2](6),
        c, is_correct
    );

    /*
    sprintf(sql, "INSERT INTO history VALUES (%f, %f, %f, %f, %f, %i);\n",
        get<0>(all_WB)[0](0, 0), get<0>(all_WB)[0](6, 6),
        get<1>(all_WB)[0](0), get<1>(all_WB)[0](6),
        c, is_correct
    );
    */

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
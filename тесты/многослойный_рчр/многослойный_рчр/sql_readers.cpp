# pragma once
# include "includes.h"
# include "sql_writers.h"
# include "functions.h"
# include "parsers.h"
# include "maths.h"





int print_SQL_result(void* result, int argc, char** argv, char** colNames) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", colNames[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}





int get_lines_count(string database_name, string table_name) {
    sqlite3* db;

    database_name = "data/" + database_name + ".db";
    const char* name = database_name.c_str();
    int rc = sqlite3_open(name, &db);
    if (rc != SQLITE_OK) {
        sqlite3_close(db);
        throw "Cannot open database";
    }


    sqlite3_stmt* stmt = nullptr;
    string querry = "SELECT COUNT(*) FROM " + table_name + ";";
    const char* sql = querry.c_str();

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
        throw runtime_error(string("prepare(count): ") + sqlite3_errmsg(db));

    int n = -1;
    if (sqlite3_step(stmt) == SQLITE_ROW)
        n = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);

    if (n == -1)
        throw "Some was accured... len=-1";

    sqlite3_close(db);

    return n;
}





int get_matrices_count() {
    int ans = get_lines_count("network", "all_matrices");
    return ans;
}





Eigen::MatrixXf read_matrix(sqlite3* db, int size_x, int size_y, string name) {
    // ---------- 2. Читаем данные ----------

    // Сортируем по row_num, а не по rowid — это единственный надёжный
    // способ восстановить исходный порядок строк.
    const string sqlData =
        "SELECT * FROM " + name + " ORDER BY row_num;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sqlData.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        throw runtime_error(string("prepare(data): ") + sqlite3_errmsg(db));

    // Первый столбец — row_num; значит всего столбцов должно быть size_x + 1.
    if (sqlite3_column_count(stmt) != size_x + 1) {
        const int got = sqlite3_column_count(stmt);
        sqlite3_finalize(stmt);
        throw runtime_error(
            "column count mismatch in " + name +
            ": expected " + to_string(size_x + 1) +
            ", got " + to_string(got));
    }

    Eigen::MatrixXf mat(size_y, size_x);
    int row = 0;
    int rc;

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        if (row >= size_y) {
            sqlite3_finalize(stmt);
            throw runtime_error("too many rows in " + name);
        }

        // (необязательно) проверим, что row_num идёт 1..size_y
        // const int rn = sqlite3_column_int(stmt, 0);
        // if (rn != row + 1) { ... }

        // Данные — со столбца 1 по столбец size_x включительно.
        for (int col = 0; col < size_x; ++col) {
            mat(row, col) =
                static_cast<float>(sqlite3_column_double(stmt, col + 1));
        }
        ++row;
    }

    if (rc != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        throw runtime_error(string("step(data): ") + sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);

    if (row != size_y)
        throw runtime_error(
            "row count mismatch in " + name +
            ": expected " + to_string(size_y) +
            ", got " + to_string(row));


    return mat;
}





// Загружает матрицу с заданным id из БД.
// Возвращает Eigen::MatrixXf размера (size_y x size_x).
Eigen::MatrixXf load_matrix(sqlite3* db, int id, string typical_name)
{
    // ---------- 1. Узнаём размеры ----------
    sqlite3_stmt* stmt = nullptr;
    const char* sqlDim =
        "SELECT size_x, size_y FROM all_matrices WHERE id = ?;";

    if (sqlite3_prepare_v2(db, sqlDim, -1, &stmt, nullptr) != SQLITE_OK)
        throw runtime_error(string("prepare(dim): ") + sqlite3_errmsg(db));

    sqlite3_bind_int(stmt, 1, id);

    int size_x = 0, size_y = 0;
    int rc = sqlite3_step(stmt);

    if (rc == SQLITE_ROW) {
        size_x = sqlite3_column_int(stmt, 0);
        size_y = sqlite3_column_int(stmt, 1);
    }
    else {
        sqlite3_finalize(stmt);
        throw runtime_error("id " + to_string(id) + " not found in all_matrices");
    }

    sqlite3_finalize(stmt);


    string name = typical_name + "_" + to_string(id);

    Eigen::MatrixXf ans = read_matrix(db, size_x + 1, size_y, name);

    return ans;
}





tuple<Eigen::MatrixXf, Eigen::VectorXf> get_WB(int index) {
    sqlite3* db;
    int rc = sqlite3_open("data/network.db", &db);
    if (rc != SQLITE_OK) {
        sqlite3_close(db);
        throw "Cannot open database";
    }

    Eigen::MatrixXf all = load_matrix(db, index, "m");

    sqlite3_close(db);

    int size_x = all.cols() - 1;
    int size_y = all.rows();

    Eigen::MatrixXf w = all.block(0, 0, size_y, size_x);
    Eigen::VectorXf b = all.col(size_x);

    tuple<Eigen::MatrixXf, Eigen::VectorXf>
        ans = make_tuple(w, b);

    return ans;
}



tuple<Eigen::VectorXf, Eigen::VectorXf> random_training_sample() {
    sqlite3* db = nullptr;
    if (sqlite3_open("data/training_data.db", &db) != SQLITE_OK)
        throw runtime_error("cannot open data/training_data.db");

    // 1) Верхняя граница id.
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT MAX(id) FROM training_data;",
        -1, &stmt, nullptr) != SQLITE_OK) {
        const string err = sqlite3_errmsg(db);
        sqlite3_close(db);
        throw runtime_error(err);
    }
    int n = -1;
    if (sqlite3_step(stmt) == SQLITE_ROW)
        n = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);

    if (n <= 0) {
        sqlite3_close(db);
        throw runtime_error("training_data is empty");
    }

    // 2) Случайный id от 0 до n.
    const int rid = rand() % (n + 1);
    //cout << "'random' id: " << rid << endl;

    // 3) Достаём строку по id.
    if (sqlite3_prepare_v2(db, "SELECT * FROM training_data WHERE id = ?1;",
        -1, &stmt, nullptr) != SQLITE_OK) {
        const string err = sqlite3_errmsg(db);
        sqlite3_close(db);
        throw runtime_error(err);
    }
    sqlite3_bind_int(stmt, 1, rid);

    if (sqlite3_step(stmt) != SQLITE_ROW) {
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        throw runtime_error("no row with id=" + to_string(rid));
    }

    const int ncols = sqlite3_column_count(stmt);
    const int n_x = 20;
    const int n_pos = ncols - 1 - n_x;   // ожидаем 9

    Eigen::VectorXf x(n_x);
    Eigen::VectorXf y(n_pos);
    for (int i = 0; i < n_x; ++i)
        x(i) = static_cast<float>(sqlite3_column_double(stmt, 1 + i));
    for (int i = 0; i < n_pos; ++i)
        y(i) = static_cast<float>(sqlite3_column_double(stmt, 1 + n_x + i));

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return make_tuple(x, y);
}





tuple<vector<Eigen::VectorXf>, vector<Eigen::VectorXf>> all_training_samples(int in_dataset) {
    sqlite3* db = nullptr;

    if (in_dataset == 1) {
        if (sqlite3_open("data/training_data.db", &db) != SQLITE_OK)
            throw runtime_error("cannot open data/training_data.db");
    }
    else {
        if (sqlite3_open("data/uncnown_data.db", &db) != SQLITE_OK)
            throw runtime_error("cannot open data/uncnown_data.db");
    }

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT * FROM training_data ORDER BY RANDOM();",
        -1, &stmt, nullptr) != SQLITE_OK) {
        const string err = sqlite3_errmsg(db);
        sqlite3_close(db);
        throw runtime_error(err);
    }

    vector<Eigen::VectorXf> X;
    vector<Eigen::VectorXf> Y;

    const int n_x = 20;
    int rc;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        const int ncols = sqlite3_column_count(stmt);
        const int n_pos = ncols - 1 - n_x;   // ожидаем 9

        Eigen::VectorXf x(n_x);
        Eigen::VectorXf y(n_pos);

        for (int i = 0; i < n_x; ++i)
            x(i) = static_cast<float>(sqlite3_column_double(stmt, 1 + i));
        for (int i = 0; i < n_pos; ++i)
            y(i) = static_cast<float>(sqlite3_column_double(stmt, 1 + n_x + i));

        X.push_back(move(x));
        Y.push_back(move(y));
    }

    if (rc != SQLITE_DONE) {
        const string err = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        throw runtime_error(err);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    if (X.empty())
        throw runtime_error("training_data is empty");

    return make_tuple(move(X), move(Y));
}
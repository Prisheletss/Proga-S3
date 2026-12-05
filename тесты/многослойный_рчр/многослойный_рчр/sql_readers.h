# pragma once
# include "includes.h"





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
        "SELECT * FROM " + name + ";";
    
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sqlData.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        throw runtime_error(string("prepare(data): ") + sqlite3_errmsg(db));
    
    // Первый столбец — row_num; значит всего столбцов должно быть size_x + 1.
    if (sqlite3_column_count(stmt) != size_x + 1) {
        const int got = sqlite3_column_count(stmt);
        sqlite3_finalize(stmt);
        throw std::runtime_error(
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
        throw std::runtime_error("id " + to_string(id) + " not found in all_matrices");
    }
   
    sqlite3_finalize(stmt);

    
    string name = typical_name + "_" + to_string(id);
    
    Eigen::MatrixXf ans = read_matrix(db, size_x+1, size_y, name);
    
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
    Eigen::VectorXf b = all.col(size_x - 1);
    
    tuple<Eigen::MatrixXf, Eigen::VectorXf>
        ans = make_tuple(w, b);
    
    return ans;
}





tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>> 
get_all_WB() {
    int n = get_matrices_count();
    
    tuple<Eigen::MatrixXf, Eigen::VectorXf> 
        one_WB;
    vector<Eigen::MatrixXf> weights;
    vector<Eigen::VectorXf> biases;
    Eigen::MatrixXf w;
    Eigen::VectorXf b;
    
    for (int i = 0; i < n; i++) {
        one_WB = get_WB(i);
        tie(w, b) = one_WB;

        weights.push_back(w);
        biases.push_back(b);
    }


    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>> 
        ans = make_tuple(weights, biases);
    return ans;
}





tuple<string, Eigen::VectorXf> get_random_word() {
    int n = get_lines_count("training_data", "training_data");

    int id = (rand() % n);

    sqlite3* db;
    int rc = sqlite3_open("data/network.db", &db);
    if (rc != SQLITE_OK) {
        sqlite3_close(db);
        throw "Cannot open database";
    }


    const char* sql = "SELECT * FROM training_data WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw runtime_error(string("prepare failed: ") + sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, id);


    tuple<string, Eigen::VectorXf> result;
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        const unsigned char* wordText = sqlite3_column_text(stmt, 0);
        string word = wordText ? reinterpret_cast<const char*>(wordText) : "";

        Eigen::VectorXf vec(9);
        for (int i = 0; i < 9; ++i) {
            // столбцы 1..9 — числа
            vec(i) = static_cast<float>(sqlite3_column_double(stmt, i + 1));
        }
        result = make_tuple(move(word), move(vec));
    }
    else if (rc == SQLITE_DONE) {
        sqlite3_finalize(stmt);
        throw runtime_error("row with id=" + to_string(id) + " not found");
    }
    else {
        string err = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw runtime_error("step failed: " + err);
    }


    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return result;
}





Eigen::VectorXf word_to_vec(string word) {

}
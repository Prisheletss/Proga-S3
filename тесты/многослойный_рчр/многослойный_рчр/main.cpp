# include <iostream>
# include <fstream>
# include <sstream>
# include <string>
# include <vector>

# include "Eigen/Dense"
# include "sqlite3.h"

using namespace std;





int print_SQL_result(void* result, int argc, char** argv, char** colNames) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", colNames[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}





// Загружает матрицу с заданным id из БД.
// Возвращает Eigen::MatrixXf размера (size_y x size_x).
Eigen::MatrixXf loadMatrix(sqlite3* db, int id)
{
    // ---------- 1. Узнаём размеры ----------
    sqlite3_stmt* stmt = nullptr;
    const char* sqlDim =
        "SELECT size_x, size_y FROM all_matrices WHERE id = ?;";

    if (sqlite3_prepare_v2(db, sqlDim, -1, &stmt, nullptr) != SQLITE_OK)
        throw std::runtime_error(std::string("prepare(dim): ") + sqlite3_errmsg(db));

    sqlite3_bind_int(stmt, 1, id);

    int size_x = 0, size_y = 0;
    int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        size_x = sqlite3_column_int(stmt, 0);
        size_y = sqlite3_column_int(stmt, 1);
    }
    else {
        sqlite3_finalize(stmt);
        throw std::runtime_error("id " + std::to_string(id) + " not found in all_matrices");
    }
    sqlite3_finalize(stmt);

    // ---------- 2. Читаем данные ----------
    // Имя таблицы: m_<id>. Имя таблицы нельзя параметризовать через bind,
    // но id — целое, так что инъекция невозможна.
    const std::string tableName = "m_" + std::to_string(id);

    // Сортируем по row_num, а не по rowid — это единственный надёжный
    // способ восстановить исходный порядок строк.
    const std::string sqlData =
        "SELECT * FROM " + tableName + " ORDER BY row_num;";

    if (sqlite3_prepare_v2(db, sqlData.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        throw std::runtime_error(std::string("prepare(data): ") + sqlite3_errmsg(db));

    // Первый столбец — row_num; значит всего столбцов должно быть size_x + 1.
    if (sqlite3_column_count(stmt) != size_x + 1) {
        const int got = sqlite3_column_count(stmt);
        sqlite3_finalize(stmt);
        throw std::runtime_error(
            "column count mismatch in " + tableName +
            ": expected " + std::to_string(size_x + 1) +
            ", got " + std::to_string(got));
    }

    Eigen::MatrixXf mat(size_y, size_x);
    int row = 0;

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        if (row >= size_y) {
            sqlite3_finalize(stmt);
            throw std::runtime_error("too many rows in " + tableName);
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
        throw std::runtime_error(std::string("step(data): ") + sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);

    if (row != size_y)
        throw std::runtime_error(
            "row count mismatch in " + tableName +
            ": expected " + std::to_string(size_y) +
            ", got " + std::to_string(row));

    return mat;
}





int main()
{
    setlocale(LC_ALL, "Russian");


    /*
    // Фиксированная матрица 2x2 (double)
    Eigen::Matrix2d mat;
    mat << 1, 2,
        3, 4;

    // Фиксированный вектор из 2-х элементов
    Eigen::Vector2d vec(5, 6);

    // Матрично-векторное умножение
    Eigen::Vector2d result = mat * vec;
    std::cout << "Результат: " << result.transpose() << std::endl;
    return 0;
    */


    sqlite3* db;
    char* err_msg = 0;
    int rc = sqlite3_open("data/network.db", &db);
    if (rc != SQLITE_OK) {
        sqlite3_close(db);
        return 1;
    }

    // Для матриц с десятками тысяч ячеек полезно отключить fsync —
    // сильно ускоряет чтение.
    sqlite3_exec(db, "PRAGMA synchronous = OFF;", nullptr, nullptr, nullptr);

    Eigen::MatrixXf m;
    try {
        m = loadMatrix(db, 1);
        cout << "size: " << m.rows() << " x " << m.cols() << "\n";
    }
    catch (const std::exception& e) {
        cerr << "error: " << e.what() << "\n";
    }

    cout << m;





    sqlite3_close(db);
    return 0;
}


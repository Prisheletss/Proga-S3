# include "sql_readers.h"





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

    /*
    // Для матриц с десятками тысяч ячеек полезно отключить fsync —
    // сильно ускоряет чтение.
    sqlite3_exec(db, "PRAGMA synchronous = OFF;", nullptr, nullptr, nullptr);

    Eigen::MatrixXf m;
    try {
        m = load_matrix(db, 1);
        cout << "size: " << m.rows() << " x " << m.cols() << "\n";
    }
    catch (const std::exception& e) {
        cerr << "error: " << e.what() << "\n";
    }

    cout << m;
    */

    vector<Eigen::MatrixXf> all_matrices = get_all_matrices(db);
    cout << all_matrices.size();





    sqlite3_close(db);
    return 0;
}


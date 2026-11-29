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





int oneline_SQL_result(vector<char*> result, int argc, char** argv, char** colNames) {
    /* 
    преднозначенно исключительно для запросов, 
    результатом которых является ровно одна строка
    (обычно по id)

    Для удобства работы с типами, выдаёт vector<string> -- 
    для дальнейшего преобразования в, например,
    int -- необходима доп обработка
    */

    for (int i = 0; i < argc; i++) {
        result.push_back(argv[i]);
    }

    return 0;
}





Eigen::Matrix2d SQL_to_Matrix(string matrix_id) {
    Eigen::Matrix2d W;



    return W;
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

    const char* query = "SELECT * FROM all_matrices;";
    /*
    rc = sqlite3_exec(db, query, print_SQL_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        printf("SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }
    */
    vector<char*> result;
    rc = sqlite3_exec(db, query, print_SQL_result, result, &err_msg);




    sqlite3_close(db);
    return 0;
}


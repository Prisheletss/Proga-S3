# include <iostream>
# include <fstream>
# include <sstream>
# include <string>
# include <vector>

# include "Eigen/Dense"
# include "sqlite3.h"

using namespace std;





int callback(void* notUsed, int colCount, char** columns, char** colNames)
{
    for (int i = 0; i < colCount; i++)
    {
        printf("%s = %s\n", colNames[i], columns[i] ? columns[i] : "NULL");
    }
    printf("\n");
    return 0;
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
    if (rc != SQLITE_OK)
    {
        sqlite3_close(db);
        return 1;
    }


    const char* sql = "SELECT * FROM all_matrices";
    rc = sqlite3_exec(db, sql, callback, 0, &err_msg);
    if (rc != SQLITE_OK)
    {
        printf("SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return 1;
    }



    sqlite3_close(db);
    return 0;
}


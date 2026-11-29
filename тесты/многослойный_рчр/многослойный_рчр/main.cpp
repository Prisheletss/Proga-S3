# include <iostream>
# include <fstream>
# include <sstream>
# include <string>
# include <vector>

# include "Eigen/Dense"
# include "sqlite3.h"

using namespace std;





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
    int result = sqlite3_open("data/network.db", &db);
    printf("result = %d\n", result);
    sqlite3_close(db);
}


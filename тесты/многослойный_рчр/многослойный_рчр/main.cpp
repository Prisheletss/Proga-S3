# include "sql_readers.h"
# include "maths.h"





void main()
{
    setlocale(LC_ALL, "Russian");

    Eigen::VectorXf x;
    Eigen::VectorXf y = perceptron(x);
}


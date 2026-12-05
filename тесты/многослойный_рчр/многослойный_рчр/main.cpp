# include "sql_readers.h"
# include "maths.h"





void main()
{
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(0));

    Eigen::VectorXf x(20);
    x << 12, 15, 17, 12, 11, 9, 1, 7, 5, 33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0;
    
    Eigen::VectorXf y = perceptron(x);

    cout << y;
}


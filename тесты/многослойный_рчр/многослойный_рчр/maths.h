# pragma once
# include "sql_readers.h"





Eigen::VectorXf perceptron(Eigen::VectorXf input) {
    Eigen::VectorXf ans = input;

    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        all_WB = get_all_WB();

    vector<Eigen::MatrixXf> all_W;
    vector<Eigen::VectorXf> all_B;
    tie(all_W, all_B) = all_WB;

    int n = all_B.size();
    for (int i = 0; i < n; i++) {
        ans = all_W[i] * ans + all_B[i];

        ans = ans.unaryExpr(
            [](double x) { return 1 / (1 + exp(-x)); }
        );
        /*
        вычисляет только сигмоиду, а я ещё хотел
        посмотреть, как использование различных функций
        активации влияет на скорость обучения влияет на
        скорость обучения и точность результатов
        --
        мб надо в параметр этой хрени помимо входного
        вектора подать необязательный параметр,
        являющийся индентификатором используемого метода
        */
    }

    return ans;
}
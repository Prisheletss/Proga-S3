# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "parsers.h"





float sigmoid(float x) {
    float ans = 1 + exp(-x);
    return 1 / ans;
}





float ReLU(float x) {
    float ans = x + abs(x);
    return ans / 2;
}




float softmax(Eigen::VectorXf vec, int index, float T) {
    float denominator = 0;
    for (int i = 0; i < vec.size(); i++) {
        denominator += exp(vec[i] / T);
    }

    float ans = exp(vec[index] / T);
    return ans / denominator;
}





Eigen::VectorXf softmax(Eigen::VectorXf vec, float T) {
    Eigen::VectorXf ans;
    float denominator = 0;
    int n = vec.size();

    for (int i = 0; i < n; i++) {
        denominator += exp(vec[i] / T);
    }

    for (int i = 0; i < n; i++) {
        ans << exp(vec[i] / T) / denominator;
    }

    return ans;
}





Eigen::VectorXf perceptron(Eigen::VectorXf input) {
    Eigen::VectorXf ans = input;

    tuple<Eigen::MatrixXf, Eigen::VectorXf> WB;
    Eigen::MatrixXf w;
    Eigen::VectorXf b;
    int n = get_matrices_count();

    for (int i = 0; i < n; i++) {
        WB = get_WB(i);
        tie(w, b) = WB;

        ans = w * ans;
        ans = ans + b;

        ans = ans.unaryExpr(&sigmoid);
        /*
        вычисляет только сигмоиду, а я ещё хотел
        посмотреть, как использование различных функций
        активации влияет на скорость обучения влияет на
        скорость обучения и точность результатов
        --
        мб надо в параметр этой хрени помимо входного
        вектора подать необязательный параметр,
        являющийся индентификатором используемого метода

        хочу рассмотреть варианты:
        sss 1
        sRs 2
        RRs 3

        так же, можно определять вероятности части речи, как:
        ssm 4
        sRm 5
        RRm 6
        */
    }

    return ans;
}




/*
Eigen::VectorXf perceptron(Eigen::VectorXf input) {
    Eigen::VectorXf ans = input;

    tuple<Eigen::MatrixXf, Eigen::VectorXf> WB;
    Eigen::MatrixXf w;
    Eigen::VectorXf b;
    int n = get_matrices_count();

    for (int i = 0; i < n; i++) {
        WB = get_WB(i);
        tie(w, b) = WB;

        ans = w * ans;
        ans = ans + b;

        ans = ans.unaryExpr(&sigmoid);
        /
        вычисляет только сигмоиду, а я ещё хотел
        посмотреть, как использование различных функций
        активации влияет на скорость обучения влияет на
        скорость обучения и точность результатов
        --
        мб надо в параметр этой хрени помимо входного
        вектора подать необязательный параметр,
        являющийся индентификатором используемого метода
        /
    }

    return ans;
}
*/
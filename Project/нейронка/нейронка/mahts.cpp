# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "parsers.h"



/*
========== ===== ========== ===== ========== ===== ==========                          ========== ===== ========== ===== ========== ===== ==========
                                                                ACTIVATION FUNCTIONS
========== ===== ========== ===== ========== ===== ==========                          ========== ===== ========== ===== ========== ===== ==========
*/



float sigmoid(float x) {
    float ans = 1 + exp(-x);
    return 1 / ans;
}





float id(float x) {
    return x;
}





Eigen::VectorXf softmax(Eigen::VectorXf vec, float T) {
    float denominator = 0;
    int n = vec.size();

    for (int i = 0; i < n; i++) {
        denominator += exp(vec[i] / T);
    }

    Eigen::VectorXf ans = Eigen::VectorXf::Zero(n);
    float num;

    for (int i = 0; i < n; i++) {
        num = exp(vec[i] / T);
        num = num / denominator;
        ans(i) = num;
    }

    return ans;
}



/*
========== ===== ========== ===== ========== ===== ==========                          ========== ===== ========== ===== ========== ===== ==========
                                                                     PERCEPTRON
========== ===== ========== ===== ========== ===== ==========                          ========== ===== ========== ===== ========== ===== ==========
*/



void perc_iter(Eigen::VectorXf* vec, int index, float (*op)(float)) { // perceptron iteration
    tuple<Eigen::MatrixXf, Eigen::VectorXf> WB;
    Eigen::MatrixXf w;
    Eigen::VectorXf b;

    WB = get_WB(index);
    tie(w, b) = WB;
    *vec = w * (*vec);
    *vec = (*vec) + b;
    *vec = (*vec).unaryExpr(op);
}





Eigen::VectorXf perceptron(Eigen::VectorXf input, float T) {
    cout << 1 << endl;
    Eigen::VectorXf ans = input;

    int n = get_matrices_count();
    cout << 2 << endl;
    perc_iter(&ans, 0, &sigmoid);
    cout << 3 << endl;
    perc_iter(&ans, 1, &sigmoid);
    cout << 4 << endl;
    perc_iter(&ans, 2, &id);
    cout << 5 << endl;
    ans = softmax(ans, T);
    cout << 6 << endl;
    return ans;
}
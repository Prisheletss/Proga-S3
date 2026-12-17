# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "maths.h"




tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
get_all_WB() {
    int n = get_matrices_count();

    tuple<Eigen::MatrixXf, Eigen::VectorXf>
        one_WB;
    vector<Eigen::MatrixXf> weights;
    vector<Eigen::VectorXf> biases;
    Eigen::MatrixXf w;
    Eigen::VectorXf b;

    for (int i = 0; i < n; i++) {
        one_WB = get_WB(i);
        tie(w, b) = one_WB;

        weights.push_back(w);
        biases.push_back(b);
    }


    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        ans = make_tuple(weights, biases);
    return ans;
}





string vec_index_to_word(int index) {
    if (index == 0) { return "сущ"; }
    else if (index == 1) { return "прил"; }
    else if (index == 2) { return "числ"; }
    else if (index == 3) { return "мм"; }
    else if (index == 4) { return "глаг"; }
    else if (index == 5) { return "нар"; }
    else if (index == 6) { return "прич"; }
    else if (index == 7) { return "дееприч"; }
    else if (index == 8) { return "союз"; }
}





string best_ans(Eigen::VectorXf vec) {
    int index;
    vec.maxCoeff(&index);

    return vec_index_to_word(index);
}
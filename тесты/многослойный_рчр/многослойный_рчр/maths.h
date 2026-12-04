# pragma once
# include "sql_readers.h"





Eigen::VectorXf perceptron(Eigen::VectorXf input) {
    Eigen::VectorXf ans;

    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        all_WB = get_all_WB();

    vector<Eigen::MatrixXf> all_W;
    vector<Eigen::VectorXf> all_B;
    tie(all_W, all_B) = all_WB;

    cout << all_B[0];

    return ans;
}
# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "functions.h"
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





float ReLU(float x) {
    float ans = x + abs(x);
    return ans / 2;
}





float d_ReLU(float x) { // discontinue ReLU 
    if (x < 0) {
        return -1024;
    }
    else {
        return x;
    }
}





float id(float x) {
    return x;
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





void perc_iter(Eigen::VectorXf* vec, int index, float (*op)(float), tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>> all_WB) { // perceptron iteration
    vector<Eigen::MatrixXf> all_W;
    vector<Eigen::VectorXf> all_B;
    Eigen::MatrixXf w;
    Eigen::VectorXf b;

    tie(all_W, all_B) = all_WB;
    w = all_W[index];
    b = all_B[index];

    *vec = w * (*vec);
    *vec = (*vec) + b;
    *vec = (*vec).unaryExpr(op);
}





Eigen::VectorXf perceptron(Eigen::VectorXf input) {
    Eigen::VectorXf ans = input;

    int n = get_matrices_count();

    for (int i = 0; i < n; i++) {
        perc_iter(&ans, i, &sigmoid);
    }

    return ans;
}





Eigen::VectorXf perceptron(Eigen::VectorXf input, int type, float T) {
    Eigen::VectorXf ans = input;


    perc_iter(&ans, 0, &sigmoid);
    perc_iter(&ans, 1, &sigmoid);
    
    if (type == 1) {
        perc_iter(&ans, 2, &id);
    }
    else if (type == 2) {
        perc_iter(&ans, 2, &ReLU);
    }
    else if (type == 3) {
        perc_iter(&ans, 2, &d_ReLU);
    }

    
    ans = softmax(ans, T);

    return ans;
}





Eigen::VectorXf perceptron(Eigen::VectorXf input, tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>> all_WB) {
    Eigen::VectorXf ans = input;

    int n = get_matrices_count();

    for (int i = 0; i < n; i++) {
        perc_iter(&ans, i, &sigmoid, all_WB);
    }

    return ans;
}





Eigen::VectorXf perceptron(Eigen::VectorXf input, int type, float T, tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>> all_WB) {
    Eigen::VectorXf ans = input;


    perc_iter(&ans, 0, &sigmoid, all_WB);
    perc_iter(&ans, 1, &sigmoid, all_WB);

    if (type == 1) {
        perc_iter(&ans, 2, &id, all_WB);
    }
    else if (type == 2) {
        perc_iter(&ans, 2, &ReLU, all_WB);
    }
    else if (type == 3) {
        perc_iter(&ans, 2, &d_ReLU, all_WB);
    }


    ans = softmax(ans, T);

    return ans;
}



/*
========== ===== ========== ===== ========== ===== ==========                          ========== ===== ========== ===== ========== ===== ==========
                                                                  STUDYING PROCESS
========== ===== ========== ===== ========== ===== ==========                          ========== ===== ========== ===== ========== ===== ==========
*/



float cost(Eigen::VectorXf result, Eigen::VectorXf target) {
    float ans = 0, d;
    int n = result.size();

    for (int i = 0; i < n; i++) {
        d = result[i] - target[i];
        d = d * d;
        ans += d;
    }

    return ans;
}





void gradient_descend(Eigen::VectorXf arg, Eigen::VectorXf target) {
    float D = 0.01;
    float v = 1;


    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        all_WB = get_all_WB(),
        all_WB_;
    
    vector<Eigen::MatrixXf> all_W, all_W_;
    vector<Eigen::VectorXf> all_B, all_B_;
    Eigen::MatrixXf w, w_;
    Eigen::VectorXf b, b_;

    tie(all_W, all_B) = all_WB;


    Eigen::VectorXf result = perceptron(arg);
    float c_0 = cost(result, target), c, res;

    string col_name;

    int deep = all_W.size();
    int size_x, size_y;



    for (int id = 0; id < deep; id++) {
        w = all_W[id];
        b = all_B[id];

        size_x = w.cols();
        size_y = w.rows();

        for (int y = 0; y < size_y; y++) {
            printf("matrix: %i, row: %i/%i\n", id, y, size_y);

            for (int x = 0; x < size_x; x++) {
                all_W_ = all_W;

                w_ = w;
                w_(y, x) += D;

                all_W_[id] = w_;
                all_WB_ = make_tuple(all_W_, all_B);

                result = perceptron(arg, all_WB_);
                c = cost(result, target);
                res = c - c_0;
                res = res / D;
                res = w_(y, x) + res;

                //cout << "result:\n" << result << "\n\ntarget:\n" << target << "\n\ncost: " << c << "\ndelta: " << delta << "\n\n\n";

                update_table("network", id, y, x, res);
            }

            all_B_ = all_B;

            b_ = b;
            b_(y) += D;

            all_B_[id] = b_;
            all_WB_ = make_tuple(all_W, all_B_);

            result = perceptron(arg, all_WB_);
            c = cost(result, target);
            res = c - c_0;
            res /= D;
            res = b_(y) + res;

            update_table("network", id, y, -1, res);
        }
    }
}
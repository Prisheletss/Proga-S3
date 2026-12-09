# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "functions.h"
# include "parsers.h"

// activations functions
float sigmoid(float x);
float ReLU(float x);
float d_ReLU(float x);
float id(float x);
float softmax(Eigen::VectorXf vec, int index, float T);
Eigen::VectorXf softmax(Eigen::VectorXf vec, float T);

// perceptron
void perc_iter(Eigen::VectorXf* vec, int index, float (*op)(float));
void perc_iter(Eigen::VectorXf* vec, int index, float (*op)(float), tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>* all_WB);
Eigen::VectorXf perceptron(Eigen::VectorXf input);
Eigen::VectorXf perceptron(Eigen::VectorXf input, int type, float T);
Eigen::VectorXf perceptron(Eigen::VectorXf input, tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>* all_WB);
Eigen::VectorXf perceptron(Eigen::VectorXf input, int type, float T, tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>* all_WB);

// studying process
float cost(Eigen::VectorXf result, Eigen::VectorXf target);
void gradient_descend(Eigen::VectorXf arg, Eigen::VectorXf target, float c_0, tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>* all_WB);
# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "parsers.h"

float sigmoid(float x);
float ReLU(float x);
float softmax(Eigen::VectorXf vec, int index, float T);
Eigen::VectorXf softmax(Eigen::VectorXf vec, float T);
Eigen::VectorXf perceptron(Eigen::VectorXf input);
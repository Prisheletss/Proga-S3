# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "parsers.h"

// activations functions
float sigmoid(float x);
float id(float x);
Eigen::VectorXf softmax(Eigen::VectorXf vec, float T);

// perceptron
void perc_iter(Eigen::VectorXf* vec, int index, float (*op)(float));
Eigen::VectorXf perceptron(Eigen::VectorXf input, float T);
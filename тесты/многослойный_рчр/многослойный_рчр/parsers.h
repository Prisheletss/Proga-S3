# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "functions.h"
# include "maths.h"

tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>> get_all_WB();
string vec_index_to_word(int index);
string best_ans(Eigen::VectorXf vec);
int best_ans_index(Eigen::VectorXf vec);
string rand_ans(Eigen::VectorXf vec);
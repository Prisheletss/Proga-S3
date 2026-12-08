# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "functions.h"
# include "maths.h"

tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>> get_all_WB();
int russianLetterNumber(char32_t cp);
vector<char32_t> utf8ToCodepoints(const string& s);
Eigen::VectorXf word_to_vec(const string& word);
string vec_index_to_word(int index);
string best_ans(Eigen::VectorXf vec);
int best_ans_index(Eigen::VectorXf vec);
string rand_ans(Eigen::VectorXf vec);
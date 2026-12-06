# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "functions.h"
# include "maths.h"

tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>> get_all_WB();
int russianLetterNumber(char32_t cp);
vector<char32_t> utf8ToCodepoints(const string& s);
Eigen::VectorXf word_to_vec(const string& word);
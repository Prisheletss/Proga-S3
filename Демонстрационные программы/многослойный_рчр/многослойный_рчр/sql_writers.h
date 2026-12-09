# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "functions.h"
# include "parsers.h"
# include "maths.h"

bool copyDatabase(const std::string& srcPath, const std::string& dstPath);
void save_all_WB(tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>* all_WB);
void save_history(Eigen::VectorXf x, Eigen::VectorXf target, float c);
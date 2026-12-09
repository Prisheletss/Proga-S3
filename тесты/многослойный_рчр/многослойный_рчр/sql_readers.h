# pragma once
# include "includes.h"
# include "sql_writers.h"
# include "functions.h"
# include "parsers.h"
# include "maths.h"

int print_SQL_result(void* result, int argc, char** argv, char** colNames);
int get_lines_count(string database_name, string table_name);
int get_matrices_count();
Eigen::MatrixXf read_matrix(sqlite3* db, int size_x, int size_y, string name);
Eigen::MatrixXf load_matrix(sqlite3* db, int id, string typical_name);
tuple<Eigen::MatrixXf, Eigen::VectorXf> get_WB(int index);
tuple<Eigen::VectorXf, Eigen::VectorXf> random_training_sample();
tuple<vector<Eigen::VectorXf>, vector<Eigen::VectorXf>> all_training_samples(int in_dataset);
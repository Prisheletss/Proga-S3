# pragma once
# include "sql_readers.h"





Eigen::VectorXf perceptron(Eigen::VectorXf input) {
	Eigen::VectorXf ans;

	vector<Eigen::MatrixXf> all_matrices = get_all_matrices();
	Eigen::MatrixXf W;
	for (int i = 0; i < all_matrices.size(); i++) {
		W = all_matrices[i];

	}
}
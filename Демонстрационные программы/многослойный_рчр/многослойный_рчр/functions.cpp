# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "parsers.h"
# include "maths.h"





void random_word_test(int type, float T) {
    tuple<string, Eigen::VectorXf> line = get_random_word();
    string word;

    Eigen::VectorXf res, x;

    tie(word, res) = line;
    x = word_to_vec(word);

    Eigen::VectorXf y = perceptron(x, type, T);
    string part = rand_ans(y);

    cout << word << ": " << part << endl;
}
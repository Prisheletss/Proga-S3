# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "parsers.h"
# include "maths.h"





void study_limited(int limit) {
    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        all_WB;
    tuple<Eigen::VectorXf, Eigen::VectorXf>
        sample;
    Eigen::VectorXf target, x;
    int iters = 0;
    float c_0;

    for (int iters = 0; iters < limit; iters++) {
        cout << "done: " << iters << " iterations\r";

        all_WB = get_all_WB();

        sample = random_training_sample();

        tie(x, target) = sample;

        Eigen::VectorXf result = perceptron(x);
        c_0 = cost(result, target);

        gradient_descend(x, target, c_0, &all_WB);
        save_history(result, target, c_0);
    }
}





void study_forever() {
    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        all_WB;
    tuple<Eigen::VectorXf, Eigen::VectorXf>
        sample;
    Eigen::VectorXf target, x;
    int iters = 0;
    float c_0;

    while (true) {
        cout << "done: " << iters << " iterations\r";
        iters++;

        all_WB = get_all_WB();

        sample = random_training_sample();

        tie(x, target) = sample;

        Eigen::VectorXf result = perceptron(x);
        c_0 = cost(result, target);

        gradient_descend(x, target, c_0, &all_WB);
        save_history(result, target, c_0);
    }
}





void study_once_all() {
    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        all_WB;
    tuple<vector<Eigen::VectorXf>, vector<Eigen::VectorXf>>
        training_data = all_training_samples(1);
    Eigen::VectorXf
        correctness = Eigen::VectorXf::Zero(9),
        parts_all = Eigen::VectorXf::Zero(9),
        result, target, x;

    int n = get<0>(training_data).size();
    float c_0;
    
    for (int iters = 0; iters < n; iters++) {
        cout << "done: " << iters << " iterations\r";

        all_WB = get_all_WB();

        x = get<0>(training_data)[iters];
        target = get<1>(training_data)[iters];

        Eigen::VectorXf result = perceptron(x);
        c_0 = cost(result, target);

        gradient_descend(x, target, c_0, &all_WB);
        save_history(result, target, c_0);
    }
}





void tester(int in_dataset) {
    tuple<vector<Eigen::VectorXf>, vector<Eigen::VectorXf>> 
        training_data = all_training_samples(in_dataset);
    Eigen::VectorXf
        correctness = Eigen::VectorXf::Zero(9),
        parts_all = Eigen::VectorXf::Zero(9),
        result;

    int n = get<0>(training_data).size();
    int index_res, index_targ;
    
    cout << "start testing" << endl << endl;
    for (int i = 0; i < n; i++) {
        parts_all += get<1>(training_data)[i];

        result = perceptron(get<0>(training_data)[i]);

        result.maxCoeff(&index_res);
        get<1>(training_data)[i].maxCoeff(&index_targ);

        if (index_res == index_targ) {
            correctness += get<1>(training_data)[i];
        }
    }

    
    for (int i = 0; i < 9; i++) {
        correctness(i) /= parts_all(i);
    }

    cout << "at all words:\n" << parts_all << endl << endl;
    
    if (in_dataset == 1) {
        cout << "in-dataset correctness:\n";
    }
    else {
        cout << "unknown words correctness:\n";
    }

    cout << correctness << endl << endl;
}





void study_and_test() {
    cout << "before studying: " << endl;
    tester(1);
    tester(0);

    study_once_all();

    cout << endl << endl << "after studying" << endl;
    tester(1);
    tester(0);
}
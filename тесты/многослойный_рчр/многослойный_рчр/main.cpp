# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "functions.h"
# include "parsers.h"
# include "maths.h"





void main()
{
    //setlocale(LC_ALL, ".UTF8");
    srand((unsigned)time(0));

    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        all_WB;
    tuple<Eigen::VectorXf, Eigen::VectorXf>
        sample;
    Eigen::VectorXf target, x;
    //int iters = 0;
    
    //while (true) {
    for (int iters = 0; iters < 100; iters++) {
        cout << "done: " << iters << " iterations\r";
        //iters++;

        all_WB = get_all_WB();
        
        sample = random_training_sample();

        tie(x, target) = sample;

        Eigen::VectorXf result = perceptron(x);
        float c_0 = cost(result, target);

        gradient_descend(x, target, c_0, &all_WB);
        save_history(result, target, c_0);
    }
}
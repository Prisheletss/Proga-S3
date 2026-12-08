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
    tuple<string, Eigen::VectorXf> line;
    string word;
    Eigen::VectorXf target, x;
    int iters = 0;
    
    while (true) {
    //for (int i = 0; i < 100; i++) {
        cout << "done: " << iters << " iterations\r";
        iters++;

        line = get_random_word();

        all_WB = get_all_WB();
        tie(word, target) = line;
        x = word_to_vec(word);

        Eigen::VectorXf result = perceptron(x);
        float c_0 = cost(result, target);

        gradient_descend(x, target, c_0, &all_WB);
        save_history(result, target, c_0);
    }
}
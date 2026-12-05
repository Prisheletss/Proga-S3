# include "sql_readers.h"
# include "maths.h"
# include "parsers.h"





void main()
{
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(0));
    
    tuple<string, Eigen::VectorXf> line = get_random_word();
    string word;
    Eigen::VectorXf res, x;
    
    tie(word, res) = line;
    x = word_to_vec(word);
    
    Eigen::VectorXf y = perceptron(x);

    cout << y;
}


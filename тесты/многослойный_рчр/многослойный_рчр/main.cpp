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
    
    tuple<string, Eigen::VectorXf> line = get_random_word();
    string word;

    Eigen::VectorXf res, x;

    tie(word, res) = line;
    x = word_to_vec(word);

    gradient_descend(x, res);
}
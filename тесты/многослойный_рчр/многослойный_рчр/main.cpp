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

    tuple<string, Eigen::VectorXf> line;
    string word;
    Eigen::VectorXf target, x;
    
    /*
    while (true) {
        line = get_random_word();

        tie(word, target) = line;
        x = word_to_vec(word);

        gradient_descend(x, target);
    }
    */

    line = get_random_word();

    tie(word, target) = line;
    x = word_to_vec(word);

    gradient_descend(x, target);
}
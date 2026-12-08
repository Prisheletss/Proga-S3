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

    cout << "before studying: " << endl;
    tester(1);
    tester(0);

    study_once_all();

    cout << endl << endl << "after studying" << endl;
    tester(1);
    tester(0);
}
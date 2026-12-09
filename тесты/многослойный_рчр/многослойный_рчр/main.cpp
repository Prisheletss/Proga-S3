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

    /*
    while (true) {
        study_and_test();
        cout << "\n\n\n\n";
    }
    */

    tester(1);
    tester(0);

    while (true) {
        int t;
        cout << "end";
        cin >> t;
    }
}
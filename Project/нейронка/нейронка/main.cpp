# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "parsers.h"
# include "maths.h"





int main() {
    Eigen::VectorXf word(20);
    string line;
    float T;

    

    ifstream in_file("data/python_out.txt"); // окрываем файл для чтения
    if (in_file.is_open())
    {
        getline(in_file, line);
        //cout << line << endl;
        T = stof(line);
        
        for (int i = 0; i < 20; i++) {
            getline(in_file, line);
            //cout << line << endl;
            word(i) = stof(line);
        }
    }
    else { return 1; }

    in_file.close();     // закрываем файл

    

    Eigen::VectorXf ans = perceptron(word, T);
    

    ofstream out_file;          // поток для записи
    out_file.open("data/cpp_ans.txt");      // открываем файл для записи
    if (out_file.is_open())
    {
        for (int i = 0; i < 9; i++) {
            out_file << to_string(ans(i)) << endl;
        }
    }
    else { return 1; }

    out_file.close();

    
	
	return 0;
}
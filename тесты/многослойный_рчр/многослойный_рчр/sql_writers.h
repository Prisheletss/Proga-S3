# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "functions.h"
# include "parsers.h"
# include "maths.h"

bool copyDatabase(const std::string& srcPath, const std::string& dstPath);
void update_table(string db_name, int matrix_id, int row_num, int col_num, float value);
import sqlite3
import os



db_file = "../data/history.db"

try:
    _ = open(db_file, 'x')
except FileExistsError:
    os.remove(db_file)

db = sqlite3.connect(db_file)
c = db.cursor()


c.execute(
"CREATE TABLE history ("
"   w_1_11 float,"
"   w_1_7_14 float,"
"   w_2_11 float,"
"   w_2_27_18 float,"
"   w_3_11 float,"
"   w_3_74_6 float,"
"   b_1_1 float,"
"   b_1_12 float,"
"   b_2_1 float,"
"   b_2_28 float,"
"   b_3_1 float,"
"   b_3_74 float,"
"   cost float,"
"   is_correct int"
");"
)


"""
c.execute(
"CREATE TABLE history ("
"   w_1_11 float,"
"   w_1_7_14 float,"
"   b_1_1 float,"
"   b_1_12 float,"
"   cost float,"
"   is_correct int"
");"
)
"""

db.commit()
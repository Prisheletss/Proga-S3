from imports import *



def history_table_creator(id):
    db_file = f"../data/history_{id}.db"

    try:
        _ = open(db_file, 'x')
    except FileExistsError:
        os.remove(db_file)
        _ = open(db_file, 'x')
        _.close()

    db = sqlite3.connect(db_file)
    c = db.cursor()


    c.execute("""
    CREATE TABLE history (
       w_1_11 float,
       w_1_20_16 float,
       w_2_11 float,
       w_2_16_13 float,
       w_3_11 float,
       w_3_13_9 float,
       b_1_1 float,
       b_1_16 float,
       b_2_1 float,
       b_2_13 float,
       b_3_1 float,
       b_3_9 float,
       cost float,
       is_correct int
    );
    """)

    db.commit()



    c.execute("""
    CREATE TABLE study_results (
        r_0 float,
        r_1 float,
        r_2 float,
        r_3 float,
        r_4 float,
        r_5 float,
        r_6 float,
        r_7 float,
        r_8 float,
        max_cost,
        avg_cost
    );
    """)

    db.commit()


    db.close()
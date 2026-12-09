from imports import *





def network_generator(id):
    db_file = f"../data/network_{id}.db"

    try:
        _ = open(db_file, 'x')
    except FileExistsError:
        os.remove(db_file)


    db = sqlite3.connect(db_file)
    c = db.cursor()



    neurons = [
        20,  # макс длина слова на вход (20 букв)
        16,
        13,
        9  # сущ, прил, числ, мм, глаг, нар, прич, дееприч, союз
    ]


    c.execute("""
    CREATE TABLE all_matrices (
       id int AUTO INCREMENT PRIMARY KEY,
       size_x int,
       size_y int
    );
    """)
    db.commit()



    for i in range(len(neurons)-1):
        print(f"layer: {i}/{len(neurons)-1}")
        request = f"INSERT INTO all_matrices VALUES ({i}, {neurons[i]}, {neurons[i+1]})"
        c.execute(request)
        db.commit()

        request = f"CREATE TABLE m_{i} (row_num float AUTO INCREMENT PRIMARY KEY, "

        for j in range(neurons[i]):
            request += f"col_{j} float"
            request += ',' if (j < neurons[i]-1) else ", b float);"

        c.execute(request)
        db.commit()

        request = f"INSERT INTO m_{i} VALUES "
        for j in range(neurons[i+1]):
            request += f"({j}, "
            for k in range(neurons[i]+1):
                request += f"{2*random() - 1}"
                request += ',' if (k < neurons[i]) else ')'
            request += ", " if (j < neurons[i+1]-1) else ';'

        c.execute(request)
        db.commit()



    db.commit()
    db.close()
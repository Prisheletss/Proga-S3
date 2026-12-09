from imports import *



a = " абвгдеёжзийклмнопрстуфхцчшщъыьэюя"
alphabet = {}
for i in range(len(a)):
    alphabet[a[i]] = i/33

symb_to_num = lambda x : alphabet[x]

def word_to_vec(word):
    word = word.lower()
    word = word + (20 - len(word))*' '
    return list(map(symb_to_num, word))





def database_initialize(is_known):
    """
    слово
    существительное (сущ)
    прилагательное (прил)
    числительное (числ)
    местоимение (мм)
    глагол (глаг)
    наречие (нар)
    причастие (прич)
    деепричастие (дееприч)
    союз (союз)
    """

    if is_known:
        db = sqlite3.connect("../data/training_data.db")
    else:
        db = sqlite3.connect("../data/uncnown_data.db")

    c = db.cursor()



    c.execute("DROP TABLE IF EXISTS training_data")

    c.execute("""CREATE TABLE training_data (
        id int,
        x_0 float, x_1 float, x_2 float, x_3 float, x_4 float, 
        x_5 float, x_6 float, x_7 float, x_8 float, x_9 float,
        x_10 float, x_11 float, x_12 float, x_13 float, x_14 float, 
        x_15 float, x_16 float, x_17 float, x_18 float, x_19 float,
        noun int(1) DEFAULT 0,
        adjective int(1) DEFAULT 0,
        numeral int(1) DEFAULT 0,
        pronoun int(1) DEFAULT 0,
        verb int(1) DEFAULT 0,
        adverb int(1) DEFAULT 0,
        participle int(1) DEFAULT 0,
        adverbial_participle int(1) DEFAULT 0,
        conjunction int(1) DEFAULT 0
    )
    """)
    db.commit()

    files = {
        "сущ": "noun",
        "прил": "adjective",
        "числ": "numeral",
        "мм": "pronoun",
        "глаг": "verb",
        "нар": "adverb",
        "прич": "participle",
        "дееприч": "adverbial_participle",
        "союз": "conjunction"
    }

    count = 0

    for filename in files:
        print(filename)

        if is_known:
            file = open(f"../data/training data/{filename}.txt", 'r', -1, "utf-8")
        else:
            file = open(f"../data/uncnown_data/{filename}.txt", 'r', -1, "utf-8")

        command = f"""
        INSERT INTO training_data (
            id, 
            x_0, x_1, x_2, x_3, x_4, 
            x_5, x_6, x_7, x_8, x_9,
            x_10, x_11, x_12, x_13, x_14, 
            x_15, x_16, x_17, x_18, x_19,
            {files[filename]}
        ) VALUES
        """
        t = 0

        for word in file:
            if t != 0:
                command += ", "
            if '\n' in word:
                word = word[0:-1]

            command += f"({t}, "

            embedding = word_to_vec(word)
            for i in embedding:
                command += f"{i}, "

            command += "1)"
            t += 1

        count += t
        command += ';'
        c.execute(command)
        db.commit()



    print("НЕТ")
    file = open(f"../data/uncnown_data/НЕТ.txt", 'r', -1, "utf-8")
    command = f"""
    INSERT INTO training_data (
        id, 
        x_0, x_1, x_2, x_3, x_4, 
        x_5, x_6, x_7, x_8, x_9,
        x_10, x_11, x_12, x_13, x_14, 
        x_15, x_16, x_17, x_18, x_19
    ) VALUES
    """
    t = 0

    for word in file:
        if t != 0:
            command += ", "
        if '\n' in word:
            word = word[0:-1]

        command += f"({t}"

        embedding = word_to_vec(word)
        for i in embedding:
            command += f", {i}"

        command += ")"
        t += 1

    count += t
    command += ';'
    c.execute(command)
    db.commit()


    db.close()

    if is_known:
        print(f"at all: {count} words in dataset")
    else:
        print(f"at all: {count} words in test set")
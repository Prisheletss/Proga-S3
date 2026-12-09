from history_table_generator import *
from database_initializer import *
from network_generator import *
from imports import *





def main(count: int):
    database_initialize(1)
    database_initialize(0)

    for id in range(count):
        print(f"matrices generated: {id}/{count}")
        history_table_creator(id)
        network_generator(id)





main(8)
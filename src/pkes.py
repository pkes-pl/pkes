import random
import copy
import math
import numpy
import argparse
import ctypes
import os

from multiprocessing import Pool
from multiprocessing import shared_memory, Process, Manager


good_cleaner = ctypes.CDLL(os.path.join(os.path.dirname(os.path.realpath(__file__)), './exclude.dll'))

global counter_all
counter_all = 0


def generate_all_values(args_dict):
    args_dict_keys = list(args_dict.keys())
    args_dict_keys.sort()
    if len(args_dict) == 0:
        return [[]]
    tmp_values = [0] * len(args_dict_keys)
    for x in range(0, 2**len(args_dict)):
        tmp_values = copy.deepcopy(tmp_values)
        if x == 0:
            yield tmp_values
            continue
        for n in reversed(range(0, len(args_dict))):
            if tmp_values[n] == 0:
                tmp_values[n] = 1
                for t in range(n + 1, len(args_dict)):
                    tmp_values[t] = 0
                break
        yield tmp_values


def test_3sat_real(expression_list, args_dict):
    display_clause(expression_list)
    args_dict_keys = list(args_dict.keys())
    args_dict_keys.sort()
    good_assignments = []
    dividend = math.pow(2, len(args_dict) - 5)
    index = 0
    args_dict_tmp = copy.deepcopy(args_dict)
    for tmp_values in generate_all_values(args_dict_tmp):
        for arg in args_dict_keys:
            if arg not in args_dict_tmp:
                tmp_values.insert(args_dict_keys.index(arg), 0)
        final_result = 1
        final_result_string = ""
        for expression in expression_list:
            tmp_final_result = calculate_real_clause_list(expression, tmp_values)
            if tmp_final_result == 0:
                break
            final_result_string += str(tmp_final_result) + "^"
            final_result &= tmp_final_result
        if final_result == 1 and tmp_final_result == 1:
            good_assignments.append(tmp_values)
        index += 1
        if index % dividend == 0:
            print(f"index {index}")

    print("Number goods: " + str(len(good_assignments)))
    return good_assignments


def calculate_real_clause(expression, candidate):
    for counter in range(0, expression[6]):
        if candidate[expression[counter + 3]] != expression[counter]:
            return 1
    return 0


def calculate_real_clause_list(expression_list,candidate):
    final_result = 1
    for expression in expression_list:
        tmp_final_result = calculate_real_clause(expression, candidate)
        # print("Clause", clause, tmp_final_result)
        final_result &= tmp_final_result
    if final_result == 0:
        return False

    return True


def generate_real_clause(*args_list):
    args_number = 3 #random.randint(1, len(args_list))
    args_clause = [0] * args_number
    args_litteral = [0] * args_number

    for count  in range(args_number):
        args_clause[count] = random.randint(0, 1)
        argument = args_list[random.randint(0, len(args_list) - 1)]
        while argument in args_litteral:
            argument = args_list[random.randint(0, len(args_list) - 1)]
        args_litteral[count] = argument

    tmp_args_litteral = args_litteral.copy()
    tmp_args_litteral.sort()
    tmp_args_clause = [0] * args_number

    for counter in range(0, len(tmp_args_litteral)):
        tmp_args_clause[counter] = args_clause[args_litteral.index(tmp_args_litteral[counter])]

    return tmp_args_clause, tmp_args_litteral


def gen_3sat_clause(args_dict, clause_n):
    clause_number = [[]] * clause_n
    for count in range(len(clause_number)):
        tmp_clause = generate_real_clause(*args_dict)
        while tmp_clause in clause_number:
            tmp_clause = generate_real_clause(*args_dict)
        clause_number[count] = tmp_clause

    full_key = list(args_dict.keys())
    full_key.sort()
    exp_counter = 0
    expression_list = numpy.full((len(clause_number), 7), -1, dtype=numpy.short)
    for exp in clause_number:
        print(exp)
        expression_list[exp_counter][0] = exp[0][0]
        expression_list[exp_counter][1] = exp[0][1]
        expression_list[exp_counter][2] = exp[0][2]
        expression_list[exp_counter][3] = full_key.index(exp[1][0])
        expression_list[exp_counter][4] = full_key.index(exp[1][1])
        expression_list[exp_counter][5] = full_key.index(exp[1][2])
        expression_list[exp_counter][6] = 3
        exp_counter += 1

    return expression_list


def exclude_first(args):
    full_three = args[0]
    threes_analyze = numpy.ndarray((full_three.shape[0] * 8),
                        dtype=numpy.byte, buffer=args[1].buf)
    start = args[3]
    full_key = args[4]
    good_list = numpy.ndarray((full_three.shape[0] * len(full_key) * 8),
                              dtype=numpy.byte, buffer=args[2].buf)
    expression_list = args[5]
    is_three = args[6]
    new_indexes = args[7]
    pool_return = args[8]
    index_process = args[9]
    len_fk = len(full_key)
    new_exp_fk_0 = numpy.full((len_fk, len_fk * 4), -1, dtype=numpy.int32)
    new_exp_fk_1 = numpy.full((len_fk, len_fk * 4), -1, dtype=numpy.int32)
    one_exp_fk_0 = numpy.full((len_fk, len_fk * 10), -1, dtype=numpy.int32)
    one_exp_fk_1 = numpy.full((len_fk, len_fk * 10), -1, dtype=numpy.int32)
    n_0_exp = numpy.full((len_fk, len_fk * 20), -1, dtype=numpy.int32)
    indexes = numpy.full((len_fk, len_fk * 8), -1, dtype=numpy.int32)

    for indx, exp in enumerate(expression_list):
        for i in range(0, 3):
            if exp[6] > i:
                if exp[i] == 0:
                    for k in range(0, len_fk * 4):
                        if new_exp_fk_0[exp[3 + i]][k] == -1:
                            new_exp_fk_0[exp[3 + i]][k] = indx
                        if new_exp_fk_0[exp[3 + i]][k] == indx:
                            break
                else:
                    for k in range(0, len_fk * 4):
                        if new_exp_fk_1[exp[3 + i]][k] == -1:
                            new_exp_fk_1[exp[3 + i]][k] = indx
                        if new_exp_fk_1[exp[3 + i]][k] == indx:
                            break

        if new_indexes.shape[0] == 0 or indx not in new_indexes:
            continue
        for i in range(0, 3):
            if exp[6] > i:
                if exp[i] == 0:
                    for k in range(0, len_fk * 20):
                        if one_exp_fk_0[exp[3 + i]][k] == -1:
                            one_exp_fk_0[exp[3 + i]][k] = indx
                            break
                        if one_exp_fk_0[exp[3] + i][k] == indx:
                            break
                else:
                    for k in range(0, len_fk * 20):
                        if one_exp_fk_1[exp[3 + i]][k] == -1:
                            one_exp_fk_1[exp[3 + i]][k] = indx
                            break
                        if one_exp_fk_1[exp[3] + i][k] == indx:
                            break

    status = good_cleaner.exclude_all_min (
        threes_analyze.ctypes.data_as(ctypes.POINTER(ctypes.c_ubyte)),
        ctypes.c_int32(len(full_key)),
        full_three.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        good_list.ctypes.data_as(ctypes.POINTER(ctypes.c_byte)),
        ctypes.c_int32(full_three.shape[0]),
        expression_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(expression_list.shape[0]),
        one_exp_fk_0.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        one_exp_fk_1.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        ctypes.c_int32(new_indexes.shape[0]),
        ctypes.c_int32(is_three),
        new_exp_fk_0.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        new_exp_fk_1.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        n_0_exp.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        indexes.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        ctypes.c_int32(start),
    )

    if status == -1:
        pool_return[index_process] = -1

    pool_return[index_process] = start


def clean_threes(args):
    full_three_part = copy.deepcopy(args[0])
    full_size = args[1]
    threes_analyze = numpy.ndarray((full_size * 8),
                        dtype=numpy.byte, buffer=args[2].buf)
    start = args[3]
    full_key = args[4]
    indexes = copy.deepcopy(args[5])
    len_fk = len(full_key)
    three_in_d = numpy.full((int((len_fk - 3) * (len_fk - 4) / 2 * 3), 7), 0, dtype=numpy.int32)
    double_list = numpy.zeros((len(full_key), len(full_key), 5), dtype=numpy.int32)
    tmp_keys = numpy.zeros((len(full_key), 3), dtype=numpy.int32)

    # print("Start", start)
    counter_clean = good_cleaner.clean_threes(
                        threes_analyze.ctypes.data_as(ctypes.POINTER(ctypes.c_ubyte)),
                        ctypes.c_int32(start),
                        ctypes.c_int32(len_fk),
                        indexes.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
                        full_three_part.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
                        ctypes.c_int32(full_three_part.shape[0]),
                        double_list.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
                        tmp_keys.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
                        three_in_d.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),)
    if counter_clean == -1:
        return threes_analyze[start: start + len(full_three_part)], start, -1

    print("Counter clean", counter_clean)
    if counter_clean == 0:
        return threes_analyze[start: start + len(full_three_part)], start, False

    # print("START", start, start + len(full_three_part), threes_analyze.shape[0])
    return threes_analyze[start: start + len(full_three_part)], start, True


def display_clause(expression_list):
    # print("Clause:", clause_number)
    string_clause = ""
    for exp in expression_list:
        tmp_string_clause = ""
        for counter in range(exp[6]):
            if exp[counter]:
                tmp_string_clause += exp[counter + 3] + "+"
            else:
                tmp_string_clause += "!" + exp[counter + 3] + "+"
        string_clause += "(" + tmp_string_clause[:-1] + ")^"

    print("Clause", string_clause[:-1])


def get_full_three(full_key):
    fk_len = len(full_key)
    full_three = numpy.full((int(fk_len * (fk_len - 1) * (fk_len - 2) / 6), 3), -1, dtype=numpy.short)

    counter = good_cleaner.get_full_three (
        full_three.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(fk_len)
    )

    return full_three[0:counter]


def first_step(expression_list, threes_analyze, good_list, full_three,
               full_key, num_set, num_core, is_three, new_indexes):
    good_list_split = []
    size = math.ceil(full_three.shape[0] / num_set)
    manager = Manager()
    pool_return = manager.list()
    if size > 3000:
        split_i = 0
        indx = 0
        while split_i < full_three.shape[0]:
            pool_return.append([])
            good_list_split.append([full_three[split_i:split_i + size, :],
                                    threes_analyze,
                                    good_list[indx],
                                    split_i, full_key, expression_list,
                                    is_three, new_indexes, pool_return, indx])
            split_i += size
            indx += 1

        proc_list = []
        for good_list_split_part in good_list_split:
            proc_list.append(Process(target=exclude_first, args=[good_list_split_part]))
        for proc_t in proc_list:
            proc_t.start()
        for proc_t in proc_list:
            proc_t.join()
        for pool_ret in pool_return:
            if pool_ret == -1:
                return 0

    else:
        pool_return.append([])
        exclude_first([full_three, threes_analyze, good_list,
                       0, full_key, expression_list, is_three,
                       new_indexes, pool_return, 0])
        if pool_return[0] == -1:
            return 0

    return 1


def get_threes_analyze(threes_analyze, full_three):
    threes_analyze_tmp = numpy.ndarray((full_three.shape[0] * 8),
                        dtype=numpy.ubyte, buffer=threes_analyze.buf)
    status = good_cleaner.get_threes_analyze (
        threes_analyze_tmp.ctypes.data_as(ctypes.POINTER(ctypes.c_ubyte)),
        full_three.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(full_three.shape[0])
    )

    return status


def do_clean(threes_analyze, full_three, full_indexes_to_index, full_key, num_core, num_set):
    for i in range(0, len(full_key)):
        print("Cleaning step", i)
        full_three_split = []
        size = math.ceil(full_three.shape[0] / num_set) # / 10 )
        if size > 500:
            split_i = 0
            while split_i < math.ceil(full_three.shape[0]): # / 10):
                # print(split_i, size)
                full_three_split.append([full_three[split_i:split_i+size, :], full_three.shape[0],
                                         threes_analyze, split_i,
                                         full_key, full_indexes_to_index, ])
                split_i += size
            with Pool(num_core + 1) as pool:
                pool_return = pool.map(clean_threes, full_three_split)
                for pool_ret in pool_return:
                    if pool_ret[2] == -1:
                        print("No solution")
                        return False
                for pool_ret in pool_return:
                    if pool_ret[2]:
                        break
                else:
                    print("Cleaning finished")
                    break

        else:
            _, ret_value = clean_threes([full_three, full_three.shape[0],
                                         threes_analyze, 0, full_key, full_indexes_to_index])
            if ret_value == -1:
                print("No solution")
                return False

            if ret_value is False:
                print("Cleaning finished")
                break

    return True


def get_indexes(full_three, full_key):
    indexes = numpy.full((len(full_key) - 2, len(full_key) - 2), -1, dtype=numpy.int32)

    cur_indx_2 = 3
    for indx, key in enumerate(full_three):
        key_indx_0 = key[0]
        key_indx_1 = key[1]
        key_indx_2 = key[2]
        if key_indx_2 <= cur_indx_2:
            indexes[key_indx_0][key_indx_1 - key_indx_0 - 1] = indx
        cur_indx_2 = key_indx_2

    for indx, key in enumerate(full_three):
        key_indx_0 = key[0]
        key_indx_1 = key[1]
        key_indx_2 = key[2]
        index_new = indexes[key_indx_0][key_indx_1 - key_indx_0 - 1] + key_indx_2 - key_indx_1 - 1
        if indx != index_new:
            print("indx != index_new")
            exit(1)

    return indexes


def check_solution(expression_list, threes_analyze, good_list,
                   args_dict, num_set=8, num_core=8,
                   is_first=0, new_indexes=[]):
    full_key = list(args_dict.keys())
    full_key.sort()

    expression_counter = [0, 0, 0, 0]
    for exp in expression_list:
        expression_counter[exp[6]] += 1

    print("Exp counter: 1 -", expression_counter[1], "2 -",
          expression_counter[2], "3 -", expression_counter[3], len(expression_list))
    full_three = get_full_three(full_key)

    if is_first == 1:
        print("Length of list before exclude", full_three.shape[0] * 8)

    ret_status = first_step(expression_list, threes_analyze,
                            good_list, full_three, full_key,
                            num_set, num_core, is_first, new_indexes)

    if ret_status == 0:
        return False
    ta_counter = get_threes_analyze(threes_analyze, full_three)
    if ta_counter == 0:
        return False

    print("Len after first step", ta_counter)

    return True

def get_clauses_new(tmp_final_good, full_key, expression_list):
    # print("Assignments excluded", assignment_excluded)
    expression_list_new = numpy.full((expression_list.shape[0], 7), -1, dtype=numpy.short)
    tmp_final_good_new = numpy.full(len(tmp_final_good), -1, dtype=numpy.int32)
    full_key_new = numpy.full(len(full_key), -1, dtype=numpy.int32)
    fkn_index = 0
    for indx, full_k in enumerate(full_key):
        if tmp_final_good[indx] != -1:
            continue
        full_key_new[fkn_index] = indx
        fkn_index += 1

    args_dict = {}
    for indx, val in enumerate(tmp_final_good):
        if val == -1:
            args_dict[str(indx)] = 0
        tmp_final_good_new[indx] = val

    # print("Len exp list before", len(expression_list))
    cur_index = good_cleaner.get_clauses_new (
        expression_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        expression_list_new.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        tmp_final_good_new.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        full_key_new.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        ctypes.c_int32(expression_list.shape[0]),
        ctypes.c_int32(len(full_key_new))
    )
    expression_list_new = expression_list_new[0:cur_index, :]
    # print("Len exp list after", len(expression_list_new))

    return expression_list_new, args_dict


def get_new_expression(args):
    full_three = args[0]
    threes_analyze = numpy.ndarray((full_three.shape[0] * 8),
                        dtype=numpy.ubyte, buffer=args[1].buf)
    full_key = args[2]
    no_double = args[3]
    start = args[4]
    new_expressions = numpy.full((10000, 7), -1, dtype=numpy.short)
    exp_mask = numpy.zeros((len(full_key) * len(full_key), 4), dtype=numpy.byte)
    len_new_exp = good_cleaner.get_new_expressions(
        threes_analyze.ctypes.data_as(ctypes.POINTER(ctypes.c_ubyte)),
        new_expressions.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        full_three.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        exp_mask.ctypes.data_as(ctypes.POINTER(ctypes.c_byte)),
        ctypes.c_int32(full_three.shape[0]),
        ctypes.c_int32(full_three.shape[0]),
        ctypes.c_int32(new_expressions.shape[0]),
        ctypes.c_int32(len(full_key)),
        ctypes.c_int32(no_double),
        ctypes.c_int32(start),
    )

    return new_expressions, len_new_exp


def get_new_expressions(threes_analyze, full_three, full_key, num_set, num_core, no_double):
    full_three_split = []
    size = math.ceil(full_three.shape[0] / num_set)  # / 10 )
    if size > 500:
        split_i = 0
        while split_i < math.ceil(full_three.shape[0]):  # / 10):
            full_three_split.append([full_three[split_i:split_i + size, :],
                                     #threes_analyze[split_i:split_i + size],
                                     threes_analyze,
                                     full_key, no_double, split_i])
            split_i += size
        with Pool(num_core) as pool:
            pool_return = pool.map(get_new_expression, full_three_split)
            new_expressions = numpy.full((num_core * 10000, 7), -1, dtype=numpy.short)
            exp_mask = numpy.zeros((len(full_key) * len(full_key), 4), dtype=numpy.int32)
            new_indx = 0
            for pool_ret in pool_return:
                for pool_r in pool_ret[0]:
                    if pool_r[0] == -1:
                        break
                    if pool_r[6] == 2:
                        if exp_mask[int(pool_r[3]) * len(full_key) + int(pool_r[4])][pool_r[0] * 2 + pool_r[1]] == 0:
                            new_expressions[new_indx] = pool_r
                            new_indx += 1
                            exp_mask[int(pool_r[3]) * len(full_key) + int(pool_r[4])][pool_r[0] * 2 + pool_r[1]] = 1
                    else:
                        new_expressions[new_indx] = pool_r
                        new_indx += 1
            len_new_exp = new_indx

    else:
        new_expressions, len_new_exp = get_new_expression([full_three, threes_analyze, full_key, no_double, 0])

    return new_expressions, len_new_exp


def reduce_new_expressions(expression_new,
                           new_indexes, num_core):
    rem_indexes = numpy.full(expression_new.shape[0], -1, dtype=numpy.int32)

    len_rem_indexes = good_cleaner.reduce_new_expressions(
        expression_new.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        rem_indexes.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        ctypes.c_int32(expression_new.shape[0]),
    )

    rem_indexes = rem_indexes[0:len_rem_indexes]

    indx_more = 0
    new_more = 0
    expression_new_tmp = numpy.full((expression_new.shape[0] - rem_indexes.shape[0], 7), -1, dtype=numpy.short)
    new_indexes_tmp = numpy.full(num_core * 10000, -1, dtype=numpy.int32)
    double_counter = 0
    for indx, exp in enumerate(expression_new):
        if indx not in rem_indexes:
            if exp[6] == 2:
                double_counter += 1
            expression_new_tmp[indx_more] = exp
            if indx in new_indexes:
                new_indexes_tmp[new_more] = indx_more
                new_more += 1
            indx_more += 1
    new_indexes_tmp = new_indexes_tmp[0:new_more]

    return expression_new_tmp, new_indexes_tmp, double_counter


def get_new_expressions_and_indexes(expression_new, threes_analyze,
                                    full_three, full_key,
                                    num_set, num_core):
    was_three = True
    new_expressions, len_new_exp = get_new_expressions(threes_analyze, full_three, full_key,
                                                       num_set, num_core, 1)
    new_indexes = numpy.full(num_core * 10000, -1, dtype=numpy.int32)
    counter_new_indexes = good_cleaner.get_new_indexes(
        new_indexes.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        new_expressions.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        expression_new.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(expression_new.shape[0]),
        ctypes.c_int32(new_indexes.shape[0]),
    )
    new_indexes = new_indexes[0:counter_new_indexes]

    double_new_indexes = numpy.full(num_core * 10000, -1, dtype=numpy.int32)
    double_index = 0
    for new_indx in new_indexes:
        if new_expressions[new_indx][6] == 2:
            double_new_indexes[double_index] = new_indx
            double_index += 1

    if double_index > len(full_key) / 10 * 2:
        was_three = False
        new_indexes = double_new_indexes[0:double_index]

    expression_new_tmp = numpy.full((expression_new.shape[0] + new_indexes.shape[0], 7), -1, dtype=numpy.short)
    indx_more = 0
    for exp in expression_new:
        expression_new_tmp[indx_more] = exp
        indx_more += 1
    for indx, new_indx in enumerate(new_indexes):
        expression_new_tmp[indx_more] = new_expressions[new_indx]
        indx_more += 1
        new_indexes[indx] = expression_new.shape[0] + indx

    expression_new_tmp, new_indexes, double_counter = \
        reduce_new_expressions(expression_new_tmp, new_indexes, num_core)

    return expression_new_tmp, new_indexes, was_three, double_counter


def check_if_good(tmp_final_good, full_key, expression_list, num_set, num_core):
    expression_new, args_dict = get_clauses_new(tmp_final_good, full_key, expression_list)
    expression_out = expression_new
    full_key = list(args_dict.keys())
    len_fk = len(full_key)
    full_three = get_full_three(full_key)
    threes_analyze = shared_memory.SharedMemory(create=True, size=full_three.shape[0] * 8)
    good_list = []
    size = math.ceil(full_three.shape[0] / num_set)
    if size > 3000:
        split_i = 0
        while split_i < full_three.shape[0]:
            good_list.append(shared_memory.SharedMemory(create=True, size=size * len_fk * 8))
            split_i += size
    else:
        good_list = shared_memory.SharedMemory(create=True, size=full_three.shape[0] * len_fk * 8)
    is_first = 1
    new_indexes = numpy.array([])
    is_clean = True
    was_three = False

    for i in range(0, len_fk):
        if i > 0:
            is_first = 0
        result = check_solution(expression_new, threes_analyze, good_list,
                                args_dict, num_set, num_core, is_first,
                                new_indexes)
        if not result:
            for good in good_list:
                good.close()
                good.unlink()
            return [], False, expression_out

        expression_new, new_indexes, was_three_tmp, double_counter = \
            get_new_expressions_and_indexes(expression_new, threes_analyze,
                                            full_three, full_key,
                                            num_set, num_core)
        if was_three_tmp:
            was_three = True
        indx_more = expression_new.shape[0]
        print("Exp more", indx_more)
        indx_more = expression_new.shape[0]
        indx_ratio = indx_more / len_fk
        if indx_ratio < 130 and result: # and i == 0:
            expression_out = expression_new
        if new_indexes.shape[0] == 0:
            is_clean = False
            break

        if not was_three:
            if indx_ratio > 14 and i in [0, 1, 2, 3]:
                break
            elif indx_ratio > 16 and i == 4:
                break
            elif indx_ratio > 18 and i == 5:
                break
            elif indx_ratio > 20 and i > 5 and i <= 10:
                break
            elif indx_ratio > 22 and i > 10:
                break
        else:
            d_indx_ratio = double_counter / len_fk
            if d_indx_ratio > 20 and i in [0, 1, 2, 3]:
                break
            elif d_indx_ratio > 25 and i == 4:
                break
            elif d_indx_ratio > 30 and i == 5:
                break
            elif d_indx_ratio > 35 and i > 5 and i <= 10:
                break
            elif d_indx_ratio > 30 and i > 10:
                break

    if is_clean:
        indexes = get_indexes(full_three, full_key)
        result = do_clean(threes_analyze, full_three, indexes, full_key, num_core, num_set)
        if not result:
            for good in good_list:
                good.close()
                good.unlink()
            return [], False, expression_out

    threes_analyze = numpy.ndarray((full_three.shape[0] * 8),
                                    dtype=numpy.ubyte, buffer=threes_analyze.buf).copy()
    return threes_analyze, result, expression_out


def check_tmp_final(tmp_final_good, threes_analyze, full_three):
    print("check tmp ", tmp_final_good)

    index_to_val = numpy.array([[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1],
                                [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]], dtype=numpy.int32)
    for three_i, three_c in enumerate(full_three):
        three_in = []
        for three_c_i, three_c_s in enumerate(three_c):
            if tmp_final_good[three_c_s] != -1:
                three_in.append([three_c_i, three_c_s])
        if three_in:
            is_good = False
            i = 1
            counter_t = 0
            while i < 129:
                if threes_analyze[three_i] & i:
                    pass
                else:
                    val_c = index_to_val[counter_t]
                    for three_c_i, three_c_s in three_in:
                        if val_c[three_c_i] != tmp_final_good[three_c_s]:
                            break
                    else:
                        is_good = True
                counter_t += 1
                i *= 2

            if not is_good:
                print("is good false", three_i, three_c, threes_analyze[three_i])
                return False

    return True


def check_final_candidates(counter_minuses, tmp_final_good,
                           full_key, clause_number):
    print(counter_minuses)
    if len(counter_minuses) == 3:
        indexes = [[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1],
                   [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]]
    elif len(counter_minuses) == 2:
        indexes = [[0, 0], [0, 1], [1, 0], [1, 1]]
    elif len(counter_minuses) == 1:
        indexes  = [[0], [1]]
    else:
        print("Only one solution exist")
        return tmp_final_good

    for last_vals in indexes:
        tmp_final_last = copy.deepcopy(tmp_final_good)
        for indx, last_val in enumerate(last_vals):
            tmp_final_last[counter_minuses[indx]] = last_val

        print(tmp_final_last)
        if not calculate_real_clause_list(clause_number, tmp_final_last):
            print("Final candidate value does not solve the 3-SAT expression")
            continue

        return tmp_final_last
    else:
        print("No assignment. Should be")
        exit(1)


def find_final_full(expression_list, args_dict,
                    num_set=8, num_core=8):
    full_key = list(args_dict.keys())
    full_key.sort()

    threes_analyze, result = check_solution(expression_list, args_dict, num_set, num_core)
    if result is False:
        print("No solution")
        return False

    index_to_val = numpy.array([[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1],
                                [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]], dtype=numpy.int32)
    first_three_index = 0
    first_three = (0, 1, 2)
    for three_analyze in threes_analyze:
        if three_analyze >= 0:
            first_three_index = three_analyze
            break
    tmp_final_good = [-1] * len(full_key)
    tmp_final_good[0] = index_to_val[first_three_index][0]
    tmp_final_good[1] = index_to_val[first_three_index][1]
    tmp_final_good[2] = index_to_val[first_three_index][2]

    final_good = find_final([], tmp_final_good, first_three, threes_analyze, full_key, expression_list, full_three, indexes)

    print("Full key", full_key)
    print("Final good:", final_good)
    if not calculate_real_clause_list(expression_list, final_good):
        print("Final value does not solve the 3-SAT expression but should")

    return final_good


def find_final(init_indexes, tmp_final_good, first_three,
               threes_analyze, full_key,
               expression_list, full_three, indexes):
    index_to_val = numpy.array([[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1],
                                [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]], dtype=numpy.int32)

    remaining_keys = []
    counter = 3
    for rem_i, val in enumerate(tmp_final_good):
        if val == -1:
            remaining_keys.append([rem_i, counter])
            counter += 1

    print(tmp_final_good)
    print(remaining_keys)

    for rem_i, counter in remaining_keys:
        candidates = []
        index_ct = indexes[0][0] + counter - 2
        print(index_ct, threes_analyze[index_ct])
        i = 1
        counter_t = 0
        while i < 129:
            if threes_analyze[index_ct] & i:
                pass
            else:
                print("counter", counter_t)
                val = index_to_val[counter_t]
                if val[0] == tmp_final_good[first_three[0]] and val[1] == \
                        tmp_final_good[first_three[1]]:
                    candidates.append(int(val[2]))
            counter_t += 1
            i *= 2
        print("Candidates 1:", full_key[rem_i], candidates)
        if len(candidates) == 1:
            tmp_final_good[rem_i] = candidates[0]

    for rem_i, counter in remaining_keys:
        print('key num', full_key[rem_i])
        if tmp_final_good[rem_i] != -1:
            continue
        current_three = (first_three[0], first_three[1], rem_i)
        counter_minuses = []
        for val_indx, val_tmp in enumerate(tmp_final_good):
            if val_tmp == -1:
                counter_minuses.append(val_indx)
        if len(counter_minuses) <= 3:
            return check_final_candidates(counter_minuses, tmp_final_good,
                                          full_key, expression_list)
        candidates = []
        index_ct = indexes[0][0] + counter - 2
        i = 1
        counter_t = 0
        while i < 129:
            if threes_analyze[index_ct] & i:
                pass
            else:
                val = index_to_val[counter_t]
                if val[0] == tmp_final_good[first_three[0]] and val[1] == \
                        tmp_final_good[first_three[1]]:
                    candidates.append(int(val[2]))
            counter_t += 1
            i *= 2
        print("Candidates 2", full_key[rem_i], candidates)
        if len(candidates) == 1:
            continue
        else:
            is_good_0 = False
            tmp_final = copy.deepcopy(tmp_final_good)
            print("Run for ", tmp_final, current_three, current_three, candidates[0])
            tmp_final[rem_i] = candidates[0]
            tmp_final_c = copy.deepcopy(tmp_final)
            for init_i in reversed(init_indexes):
                del tmp_final_c[init_i]
            if check_tmp_final(tmp_final_c, threes_analyze, full_three):
                ta, res, _  = check_if_good(tmp_final, full_key, expression_list, 8, 8)
                if res is not False:
                    tmp_final_good = tmp_final
                    print("Is good", tmp_final)
                    is_good_0 = True

            if not is_good_0:
                tmp_final_good[rem_i] = candidates[1]

    print("Full key", full_key)
    print("Final good:", tmp_final_good)
    if not calculate_real_clause_list(expression_list, tmp_final_good):
        print("Final value does not solve the 3-SAT expression but should")
        exit(0)

    return tmp_final_good


def check_three(expression_list, full_key):
    fk_len = len(full_key)
    full_three = numpy.full((int(fk_len * (fk_len - 1) * (fk_len - 2) / 6), 15), 0, dtype=numpy.int32)
    two_list = numpy.full((1000, 3), 0, dtype=numpy.short)
    three_list = numpy.full((10000, 3), -1, dtype=numpy.short)
    four_list = numpy.full((10000, 4), -1, dtype=numpy.short)
    five_list = numpy.full((10000, 5), -1, dtype=numpy.short)
    six_list = numpy.full((10000, 6), -1, dtype=numpy.short)
    seven_list = numpy.full((10000, 7), -1, dtype=numpy.short)
    eight_list = numpy.full((10000, 8), -1, dtype=numpy.short)
    best_counter_double = numpy.full(21, -1, dtype=numpy.short)

    ft_index = 0
    for index_x, x in enumerate(full_key[0:-2]):
        for index_y, y in enumerate(full_key[index_x + 1:-1]):
            for index_z, z in enumerate(full_key[index_x + index_y + 2:]):
                full_three[ft_index][0] = index_x
                full_three[ft_index][1] = index_y + index_x + 1
                full_three[ft_index][2] = index_z + index_y + index_x + 2
                ft_index += 1

    good_cleaner.check_three(
        full_three.ctypes.data_as(ctypes.POINTER(ctypes.c_int32)),
        expression_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        two_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        three_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(int(fk_len * (fk_len - 1) * (fk_len - 2) / 6)),
        ctypes.c_int32(expression_list.shape[0]),
        1000
    )

    four_possible = numpy.full((16, 4), -1, dtype=numpy.short)
    expected_counter_double = numpy.full(20, 0, dtype=numpy.short)
    indx = 0
    for i in [[0, 0], [0, 1], [1, 0], [1, 1]]:
        for j in [[0, 0], [0, 1], [1, 0], [1, 1]]:
            four_possible[indx] = i + j
            indx += 1
    candidate = numpy.full(4, -1, dtype=numpy.short)
    counter_possible = numpy.full(16, 0, dtype=numpy.short)
    # expected_counter_double[0] = 14
    # expected_counter_double[1] = 8
    # expected_counter_double[2] = 0
    # expected_counter_double[3] = 0
    # expected_counter_double[0] = 14
    # expected_counter_double[1] = 10
    expected_counter_double[0] = 14
    expected_counter_double[1] = 11 #4
    expected_counter_double[2] = 0
    expected_counter_double[3] = 0
    good_cleaner.check_number(
        expression_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        three_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        four_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        four_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        candidate.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        counter_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        expected_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        best_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(expression_list.shape[0]),
        10000, ctypes.c_int32(len(full_key)), 3, 4, 16
    )

    five_possible = numpy.full((32, 5), -1, dtype=numpy.short)
    expected_counter_double = numpy.full(20, 0, dtype=numpy.short)
    indx = 0
    for i in [[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1], [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]]:
        for j in [[0, 0], [0, 1], [1, 0], [1, 1]]:
            five_possible[indx] = i + j
            indx += 1
    candidate = numpy.full(5, -1, dtype=numpy.short)
    counter_possible = numpy.full(32, 0, dtype=numpy.short)
    # four_list[0] = [115, 128, 147, 206]
    # four_list[1] = [-1, -1, -1, -1]
    # expected_counter_double[0] = 32
    # expected_counter_double[1] = 30
    # expected_counter_double[2] = 12
    # expected_counter_double[3] = 4
    expected_counter_double[0] = 30
    expected_counter_double[1] = 26
    expected_counter_double[2] = 12
    expected_counter_double[3] = 4

    good_cleaner.check_number(
        expression_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        four_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        five_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        five_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        candidate.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        counter_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        expected_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        best_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(expression_list.shape[0]),
        10000, ctypes.c_int32(len(full_key)), 4, 5, 32
    )

    for five in five_list:
        if five[0] == -1:
            break
        print(five)
        key_to_indx = []
        for five_v in five:
            key_to_indx.append(five_v)
        pre_initial_val = {}
        ret_status = check_initial(key_to_indx, 0, pre_initial_val, full_key,
                                   expression_list, 1, 1)

    six_possible = numpy.full((64, 6), -1, dtype=numpy.short)
    expected_counter_double = numpy.full(20, 0, dtype=numpy.short)
    indx = 0
    for i in [[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1], [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]]:
        for j in [[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1], [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]]:
            six_possible[indx] = i + j
            indx += 1
    candidate = numpy.full(6, -1, dtype=numpy.short)
    counter_possible = numpy.full(64, 0, dtype=numpy.short)
    # expected_counter_double[0] = 64
    # expected_counter_double[1] = 64
    # expected_counter_double[2] = 50
    # expected_counter_double[3] = 40
    # uuf250
    # expected_counter_double[0] = 62
    # expected_counter_double[1] = 60
    # expected_counter_double[2] = 40
    # expected_counter_double[3] = 28
    # expected_counter_double[4] = 18

    expected_counter_double[0] = 60
    expected_counter_double[1] = 52
    expected_counter_double[2] = 40
    expected_counter_double[3] = 28
    expected_counter_double[4] = 14

    good_cleaner.check_number(
        expression_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        five_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        six_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        six_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        candidate.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        counter_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        expected_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        best_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(expression_list.shape[0]),
        10000, ctypes.c_int32(len(full_key)), 5, 6, 64
    )
    for six in six_list:
        if six[0] == -1:
            break
        print(six)

    # exit(0)
    seven_possible = numpy.full((128, 7), -1, dtype=numpy.short)
    expected_counter_double = numpy.full(20, 0, dtype=numpy.short)
    indx = 0
    for i in [[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1], [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]]:
        for j in [[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1], [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]]:
            for k in [[0], [1]]:
                seven_possible[indx] = i + j + k
                indx += 1
    # six_list = numpy.full((2, 6), -1, dtype=numpy.short)
    # six_list[0] = [22, 123, 160, 186, 190, 246]
    candidate = numpy.full(7, -1, dtype=numpy.short)
    counter_possible = numpy.full(128, 0, dtype=numpy.short)
    expected_counter_double[0] = 2
    expected_counter_double[1] = 2
    expected_counter_double[2] = 2
    expected_counter_double[3] = 2
    expected_counter_double[4] = 40
    expected_counter_double[5] = 50
    # expected_counter_double[6] = 20
    expected_counter_double[6] = 30
    expected_counter_double[9] = 16

    good_cleaner.check_number(
        expression_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        six_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        seven_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        seven_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        candidate.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        counter_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        expected_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        best_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(expression_list.shape[0]),
        10000, ctypes.c_int32(len(full_key)), 6, 7, 128
    )
    eight_possible = numpy.full((256, 8), -1, dtype=numpy.short)
    expected_counter_double = numpy.full(20, 0, dtype=numpy.short)
    indx = 0
    for i in [[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1], [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]]:
        for j in [[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1], [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]]:
            for k in [[0, 0], [0, 1], [1, 0], [1, 1]]:
                eight_possible[indx] = i + j + k
                indx += 1
    # six_list = numpy.full((2, 6), -1, dtype=numpy.short)
    # six_list[0] = [22, 123, 160, 186, 190, 246]
    candidate = numpy.full(8, -1, dtype=numpy.short)
    counter_possible = numpy.full(256, 0, dtype=numpy.short)
    expected_counter_double[0] = 2
    expected_counter_double[1] = 2
    expected_counter_double[2] = 2
    expected_counter_double[3] = 2
    expected_counter_double[4] = 60
    expected_counter_double[5] = 50
    # expected_counter_double[6] = 20
    expected_counter_double[6] = 40
    expected_counter_double[9] = 50

    good_cleaner.check_number(
        expression_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        seven_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        eight_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        eight_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        candidate.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        counter_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        expected_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        best_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(expression_list.shape[0]),
        10000, ctypes.c_int32(len(full_key)), 7, 8, 256
    )
    return


def get_candidate(expression_list,
                  full_key,
                  key_to_indx,
                  pre_possible,
                  pre_list_len = 1,
                  possible_cunter_len = 2):
    pre_list = numpy.full(len(full_key), -1, dtype=numpy.short)
    post_list = numpy.full((len(full_key), len(key_to_indx) + 1), -1, dtype=numpy.short)
    best_counter_double = numpy.full(21, -1, dtype=numpy.short)

    for indx, key_indx in enumerate(key_to_indx):
        pre_list[indx] = key_indx
    possible_list = numpy.full((2, len(key_to_indx) + 1), -1, dtype=numpy.short)
    expected_counter_double = numpy.full(20, 0, dtype=numpy.short)
    indx = 0
    for k in [[0], [1]]:
        possible_list[indx] = pre_possible + k
        indx += 1

    candidate = numpy.full(len(key_to_indx) + 1, -1, dtype=numpy.short)
    counter_possible = numpy.full(2, 0, dtype=numpy.short)
    expected_counter_double[1] = 0
    best_candidate = good_cleaner.check_number(
        expression_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        pre_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        post_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        possible_list.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        candidate.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        counter_possible.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        expected_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        best_counter_double.ctypes.data_as(ctypes.POINTER(ctypes.c_short)),
        ctypes.c_int32(expression_list.shape[0]), pre_list_len, len(full_key),
        len(key_to_indx), len(key_to_indx) + 1, possible_cunter_len
    )
    best_candidate_list = []
    for key in post_list[best_candidate]:
        best_candidate_list.append(int(key))
    best_candidate_list.sort()

    best_double_index = 0
    for counter_double in best_counter_double:
        if counter_double == 2:
            best_double_index += 1

    return best_candidate_list, best_double_index


def get_key_indexes_two(expression_list, full_key):
    key_dict = {}
    for key_1_i, key_1 in enumerate(full_key[:-1]):
        for key_2_i, key_2 in enumerate(full_key[key_1_i + 1:]):
            key_dict[str(key_1_i) + "-" + str(key_2_i + key_1_i + 1)] = [0, 0, 0, 0]
            # print(str(key_1_i) + "-" + str(key_2_i))

    for exp in expression_list:
        index = 2 * exp[0] + exp[1]
        key_dict[str(exp[3]) + "-" + str(exp[4])][index] += 1
        index = 2 * exp[0] + exp[2]
        key_dict[str(exp[3]) + "-" + str(exp[5])][index] += 1
        index = 2 * exp[1] + exp[2]
        key_dict[str(exp[4]) + "-" + str(exp[5])][index] += 1

    # print(key_dict)
    both_counter = {}
    for key in key_dict:
        num = 0
        sum = 0
        for val in key_dict[key]:
            if val > 0:
                num += 1
            sum += val
        both_counter[key] = [num, sum]
    # for both_key in both_counter:
    #     print(both_key, both_counter[both_key])

    both_dict = {}
    for both_key in both_counter:
        if str(both_counter[both_key][0]) not in both_dict:
            both_dict[str(both_counter[both_key][0])] = []
        both_dict[str(both_counter[both_key][0])].append([both_key, both_counter[both_key][1]])

    for both_key in both_dict:
        if int(both_key) < 2:
            continue
        print(both_key, both_dict[both_key])

    one_dict = {}
    for both_key in both_dict:
        if int(both_key) < 2:
            continue
        for both_val in both_dict[both_key]:
            indx_1, indx_2 = both_val[0].split("-")
            if indx_1 not in one_dict:
                one_dict[indx_1] = [0, []]
            one_dict[indx_1][0] += 1
            one_dict[indx_1][1].append(both_val)
            if indx_2 not in one_dict:
                one_dict[indx_2] = [0, []]
            one_dict[indx_2][0] += 1
            one_dict[indx_2][1].append(both_val)
    print("Both to one")
    for one_key in one_dict:
        if one_dict[one_key][0] < 3:
            continue
        print(one_key, one_dict[one_key])
    best_dict = {}
    for one_key in one_dict:
        if str(one_dict[one_key][0]) not in best_dict:
            best_dict[str(one_dict[one_key][0])] = []
        best_dict[str(one_dict[one_key][0])].append(one_key)

    print("best index")
    best_both_indexes = {}
    for one_key in one_dict:
        # print("Ok", one_key, one_dict[one_key])
        best_both_indexes[one_key] = 0
        for both_key in one_dict[one_key][1]:
            # print(both_key)
            indx_1, indx_2 = both_key[0].split("-")
            if indx_1 != one_key:
                best_both_indexes[one_key] += len(one_dict[indx_1][1])
            if indx_2 != one_key:
                best_both_indexes[one_key] += len(one_dict[indx_2][1])
    for key in best_both_indexes:
        print(key, best_both_indexes[key])

    # exit(0)
    best_one_dict = {}
    for one_key in one_dict:
        for one_val in one_dict[one_key][1]:
            indx_1, indx_2 = one_val[0].split("-")
            if indx_1 not in best_one_dict:
                best_one_dict[indx_1] = 0
            best_one_dict[indx_1] += 1
            if indx_2 not in best_one_dict:
                best_one_dict[indx_2] = 0
            best_one_dict[indx_2] += 1

    print("Best one")
    for one in best_one_dict:
        print(one, best_one_dict[one])
    best_one_to_max = {}
    for one in best_one_dict:
        if str(best_one_dict[one]) not in best_one_to_max:
            best_one_to_max[str(best_one_dict[one])] = []
        best_one_to_max[str(best_one_dict[one])].append(one)

    best_list = [24, 72]
    best_one_to_list = []
    for best_one in best_one_to_max:
        best_one_to_list.append(int(best_one))
    best_one_to_list.sort()
    for best_one in reversed(best_one_to_list):
        for best_max in best_one_to_max[str(best_one)]:
            best_list.append(int(best_max))
            if len(best_list) == 8:
                print("B L", best_list)
                return best_list

    best_list = []
    for best_key in list(best_dict.keys()):
        best_list.append(int(best_key))
    best_list.sort()
    best_one = []
    for best_key in reversed(best_list):
        print(best_key, best_dict[str(best_key)])
        one_key_best = {}
        for b_k in best_dict[str(best_key)]:
            print("b_k", b_k, best_one_dict[b_k])
            # for best_tmp in best_one_dict[str(b_k)]:
            one_key_best[b_k] = best_one_dict[b_k]

        for _ in range(len(one_key_best)):
            one_max = -1
            best_max = -1
            for one_tmp in one_key_best:
                if one_max < one_key_best[one_tmp]:
                    one_max = one_key_best[one_tmp]
                    best_max = one_tmp
            best_one.append(int(best_max))
            if len(best_one) == 8:
                print("B O", best_one)
                return best_one
            one_key_best[best_max] = -1
        # for best_tmp in best_dict[str(best_key)]:
        #     best_one.append(int(best_tmp))
        #     if len(best_one) == 8:
        #         print(best_one)
        #         return best_one
                #exit(0)
    # print(one_dict)

    return best_one
    return one_dict


def get_key_indexes(expression_list, full_key, init_len):
    key_dict = {}
    for key in full_key:
        key_dict[str(full_key.index(key))] = [0, 0]

    for expression in expression_list:
        for exp_i, exp_t in enumerate(expression[3:3+expression[6]]):
            if expression[exp_i] == 0:
                key_dict[str(exp_t)][0] += 1
            else:
                key_dict[str(exp_t)][1] += 1

    print(key_dict)
    for key in key_dict:
        if key_dict[key][0] < 10 or key_dict[key][1] < 10:
            continue
        print(key, key_dict[key][0], key_dict[key][1])
    # return
    both_counter = {}
    for key in key_dict:
        print(key, key_dict[key])
        sum = key_dict[key][0] + key_dict[key][1]
        min = key_dict[key][0]
        if key_dict[key][1] < min:
            min = key_dict[key][1]
        print(key, key_dict[key])
        if str(min) not in both_counter:
            both_counter[str(min)] = []
        both_counter[str(min)].append([key, sum])
    for both_key in both_counter:
        print(both_key, both_counter[both_key])

    # return both_counter
    both_list = []
    for key in both_counter.keys():
        both_list.append(int(key))
    both_list.sort()
    both_list.reverse()
    both_select = []
    # print(both_list)
    for indx in range(0, init_len):
        best_one = None
        best_sum = -1
        for both_key in both_list:
            print(both_key)
            for key in both_counter[str(both_key)]:
                if key[1] > best_sum and key[0] not in both_select:
                    best_sum = key[1]
                    best_one = key[0]
            if best_sum != -1:
                break
        both_select.append(best_one)
    final_key_indexes = []
    for both_key in both_select:
        final_key_indexes.append(int(both_key))
    final_key_indexes.sort()
    print(final_key_indexes)

    # exit(0)
    return final_key_indexes


def pre_check(tmp_final, full_key,
              expression_list):
    for exp in expression_list:
        if exp[6] == 1 and exp[0] == tmp_final[exp[3]]:
            return True
        elif exp[6] == 2 and \
                tmp_final[exp[3]] == exp[0] and \
                tmp_final[exp[4]] == exp[1]:
            return True
        elif tmp_final[exp[3]] == exp[0] and \
                tmp_final[exp[4]] == exp[1] and \
                tmp_final[exp[5]] == exp[2]:
            return True

    expression_list_new, args_dict = get_clauses_new(tmp_final, full_key, expression_list)
    exp_tmp = {}
    for exp in expression_list_new:
        if exp[6] == 1:
            if exp[3] in exp_tmp:
                if exp_tmp[exp[3]] != exp[0]:
                    return True
            else:
                exp_tmp[exp[3]] = exp[0]

    return False


def find_final_part(expression_list, args_dict, init_args, num_set=8, num_core=8):
    global counter_all
    full_key = list(args_dict.keys())
    full_key.sort()
    # check_three(expression_list, full_key)
    # full_three = get_full_three(full_key)
    # threes_analyze = first_step(expression_list, full_three, full_key, num_set, num_core)
    # indexes = get_indexes(full_three, full_key)
    # clean_status = do_clean(threes_analyze, full_three, indexes, full_key, num_core, num_set)

    # get_key_indexes(expression_list, full_key, 0)
    # get_key_indexes_two(expression_list, full_key)
    # check_three(expression_list, full_key)
    # exit(0)

    # uuf 250 01
    # key_to_indx = [172, 212]
    # key_to_indx = [128, 140, 144, 162, 247, 248]
    # uf 250 01
    # 106,113,121,196,222,232
    # 53, 115, 189, 235, 243
    # uuf 250 01
    # 115,128,147,206,244
    # No solution - Pre check
    # [4, 1, 5, 1, 0, 2, 4, 2, 4, 4, 3, 4, 5, 5, 5, 8, 1, 1, 1, 4, 5, 6, 4, 8, 4, 5, 3, 7]
    # TU [106 121 196 222 232]
    # [4, 4, 5, 3, 4, 4, 5, 3, 4, 3, 5, 3, 2, 1, 3, 1, 2, 5, 4, 5, 3, 5, 4, 4, 2, 3, 4, 4, 2, 2, 3, 2]
    # TU [ 53 108 115 161 189]
    # key_to_index [140, 171]
    # 35, 62, 160, 174, 190, 246
    # 62, 128, 160, 174, 190, 246
    # uf 50
    # key_to_indx = [0, 1, 2]
    # uf 100
    # key_to_indx = [0, 1, 2, 3]
    # uuf 100
    # key_to_indx = [6, 17, 35, 63]
    key_to_indx = []
    for arg in init_args.split(","):
        key_to_indx.append(int(arg.strip()))
    key_to_indx.sort()
    # key_to_indx = [68, 73, 84, 85, 127, 140, 142, 156, 165, 171, 194, 202, 214, 219, 237, 240, 242]
    # key_to_indx = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19]
    # key_to_indx = [140, 171]
    # key_to_indx = [1, 2, 3, 4, 5, 6, 8, 10, 12, 17, 19, 20, 23, 33, 37, 47, 60, 64, 66, 67, 68, 71, 74, 75, 93, 115, 119, 122, 146]
    # key_to_indx = [4, 14, 34, 110, 128, 134, 140, 144, 162, 171, 219, 222, 226, 238, 242, 247, 248]
    print("KTI", key_to_indx) #[1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0]
    # key_to_indx = [8, 18, 21, 26, 27, 57, 60, 62, 76, 83, 85, 90, 91, 98, 99, 122, 123, 127, 128, 132, 133, 140, 144, 147, 158, 159, 170, 171, 173, 177, 187, 194, 197, 202, 207, 210, 214, 221, 223, 224, 226, 227, 233, 237, 238, 240, 241, 242, 247, 248] #[1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1, 0]
    # key_to_indx = [85, 104, 132, 133, 135, 140, 144, 153, 158, 170, 171, 173, 181, 189, 197, 199, 202, 206, 207, 210, 214, 220, 227, 229, 230, 240, 241, 243, 246, 248] # [0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0]
    # Checking KTI [24, 42, 85, 140, 143, 144, 146, 159, 170, 171, 173, 178, 198, 223, 226, 230, 240, 247] [0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 1, 1, 0, 0, 1, 1, 0]
    # key_to_indx = [0, 1, 2, 32, 37, 67, 74, 100, 116, 119, 129]
    # pre_initial_val = {27: 0, 78: 0, 140: 0, 143: 0, 148:0 , 171: 1}
    # pre_initial_val = {4: 1, 14: 1, 34: 1, 110: 0, 128: 0, 134: 1, 140: 0, 144: 0, 162: 0, 171: 0, 219: 0,
    #                    222: 0, 226: 1, 238: 0, 242: 0, 247: 0}
    #pre_initial_val = {128: 0, 140: 0, 144: 0, 162: 0, 247: 1}
    pre_initial_val = {}
    ret_status = check_initial(key_to_indx, 0, pre_initial_val, full_key,
                               expression_list, num_set, num_core)
    print("GCA", counter_all)
    if ret_status is False:
        print("Expression has no solution")


def check_initial(key_to_indx,
                  best_double_index,
                  initial_pre_final_dict,
                  full_key,
                  expression_list,
                  num_set,
                  num_core):
    global counter_all
    print(counter_all, best_double_index, best_double_index / len(full_key))
    index_to_val = numpy.array([[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 1],
                                [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 1]], dtype=numpy.int32)
    values_dict = {}
    for indx in range(0, len(key_to_indx) - len(initial_pre_final_dict)):
        values_dict['a' + str(indx)] = 0
    tmp_new_list = []

    for initial_val_tmp in generate_all_values(values_dict):
        # print(key_to_indx, initial_pre_final_dict)
        tmp_final = [-1] * len(full_key)
        initial_val = []
        initial_counter = 0
        for key in key_to_indx:
            if key in initial_pre_final_dict:
                tmp_final[key] = initial_pre_final_dict[key]
                initial_val.append(initial_pre_final_dict[key])
            else:
                tmp_final[key] = initial_val_tmp[initial_counter]
                initial_val.append(initial_val_tmp[initial_counter])
                initial_counter += 1
        print("Checking KTI", key_to_indx, initial_val)
        # threes_analyze = check_if_good(tmp_final, full_key, expression_list,
        #                                num_set, num_core)
        # exit(0)
        if pre_check(tmp_final, full_key, expression_list):
            print("No solution - Pre check")
            continue

        expression_new_tmp = expression_list
        # print("Len Len", len(expression_new_tmp), len(expression_list))
        tmp_final_new, zero_counter_tmp = get_new_tmp(tmp_final, full_key, expression_list)
        tmp_new_list.append(len(full_key) - zero_counter_tmp - len(key_to_indx))
        if tmp_final_new == -1:
            print("No solution - Pre check")
            continue
        # continue

        counter_all += 1
        print("tmp_final_new", zero_counter_tmp)
        _, result, expression_new = \
            check_if_good(tmp_final_new, full_key, expression_new_tmp, num_set, num_core)

        if result is False:
            print("No solution for", tmp_final_new, zero_counter_tmp)
            continue

        exp_dict = []
        for tmp_c, tmp_final_n in enumerate(tmp_final_new):
            if tmp_final_n == -1:
                exp_dict.append(tmp_c)
        expression_new_tmp = numpy.full((expression_new.shape[0], 7), -1, dtype=numpy.short)
        for exp_i, exp_n in enumerate(expression_new):
            expression_new_tmp[exp_i][0] = exp_n[0]
            expression_new_tmp[exp_i][1] = exp_n[1]
            expression_new_tmp[exp_i][2] = exp_n[2]
            expression_new_tmp[exp_i][3] = exp_dict[exp_n[3]]
            if exp_n[4] != -1:
                expression_new_tmp[exp_i][4] = exp_dict[exp_n[4]]
            if exp_n[5] != -1:
                expression_new_tmp[exp_i][5] = exp_dict[exp_n[5]]
            expression_new_tmp[exp_i][6] = exp_n[6]

        tmp_final_new, zero_counter_tmp = get_new_tmp(tmp_final_new, full_key, expression_new_tmp)
        if tmp_final_new == -1:
            print("No solution - Pre check")
            continue

        # tmp_final is potentially good but not sure, check deeper
        if len(key_to_indx) / len(full_key) < 0.2:
            key_to_indx_tmp = []
            initial_val_tmp = []
            for key, tmp_val in enumerate(tmp_final_new):
                if tmp_val != -1:
                    key_to_indx_tmp.append(key)
                    initial_val_tmp.append(tmp_val)
            print(key_to_indx, initial_val)
            key_to_indx_tmp, best_double_index_tmp = \
                get_candidate(expression_new_tmp, full_key, key_to_indx_tmp, initial_val_tmp)
            initial_val_dict_tmp = {}
            for key, tmp_val in enumerate(tmp_final_new):
                if tmp_val != -1:
                    initial_val_dict_tmp[key] = tmp_val

            if not check_initial(key_to_indx_tmp, best_double_index_tmp,
                                 initial_val_dict_tmp, full_key,
                                 expression_new_tmp, num_set, num_core):
                continue
            else:
                return True

        # tmp_final is good with a lot of initial values. Get final value
        threes_analyze, result, expression_new = check_if_good(tmp_final, full_key, expression_list,
                                                               num_set, num_core)
        key_to_indx_tmp = []
        for indx, tmp in enumerate(tmp_final):
            if tmp != -1:
                key_to_indx_tmp.append(indx)
        # tmp_final = tmp_final_new
        print("Is good", tmp_final, threes_analyze[0])
        first_three = []
        for fk_indx in range(0, len(full_key)):
            if tmp_final[fk_indx] == -1:
                first_three.append(fk_indx)
                if len(first_three) == 3:
                    break

        print("Len three analyze", len(threes_analyze)) #, threes_analyze[0], threes_analyze[1])
        first_three = tuple(first_three)
        i = 1
        first_three_index = 0
        while i < 129:
            if threes_analyze[0] & i:
                first_three_index += 1
            else:
                break
            i *= 2

        print("FTI", first_three_index, first_three)
        tmp_final[first_three[0]] = int(index_to_val[first_three_index][0])
        tmp_final[first_three[1]] = int(index_to_val[first_three_index][1])
        tmp_final[first_three[2]] = int(index_to_val[first_three_index][2])

        full_three = get_full_three(full_key[len(key_to_indx_tmp):])
        indexes = get_indexes(full_three, full_key[len(key_to_indx_tmp):])
        final_good = find_final(key_to_indx_tmp, tmp_final, first_three,
                                threes_analyze, full_key, expression_list,
                                full_three, indexes)

        print("Full key", full_key)
        print("Final good:", final_good)
        if not calculate_real_clause_list(expression_list, final_good):
            print("Final value does not solve the 3-SAT expression but should")

        return final_good

    # print(tmp_new_list)
    return False


def calculate_new_tmp(tmp_final, full_key, expression_list):
    best_new_counter_avg = len(full_key)
    best_new_indx = -1

    for tmp_indx, tmp_val in enumerate(tmp_final):
        if tmp_val == -1:
            tmp_final_new_0 = copy.deepcopy(tmp_final)
            tmp_final_new_1 = copy.deepcopy(tmp_final)
            tmp_final_new_0[tmp_indx] = 0
            tmp_final_new_1[tmp_indx] = 1
            _, new_counter_0 = get_new_tmp(tmp_final_new_0, full_key, expression_list)
            _, new_counter_1 = get_new_tmp(tmp_final_new_1, full_key, expression_list)
            # print(tmp_indx, new_counter_0, new_counter_1)
            if (new_counter_0 + new_counter_1) / 2 < best_new_counter_avg:
                best_new_counter_avg = (new_counter_0 + new_counter_1) / 2
                best_new_indx = tmp_indx

    return best_new_indx


def get_new_tmp(tmp_final, full_key, expression_list):
    is_more_one = True
    tmp_final_new = copy.deepcopy(tmp_final)
    while is_more_one:
        is_more_one = False
        expression_list_new, args_dict = get_clauses_new(tmp_final_new, full_key, expression_list)
        list_indx = []
        for indx in range(0, len(full_key)):
            if tmp_final_new[indx] == -1:
                list_indx.append(indx)

        for exp in expression_list_new:
            if exp[6] == 1:
                # print(list_indx[exp[3]])
                is_more_one = True
                if exp[0] == 0:
                    tmp_final_new[list_indx[exp[3]]] = 1
                else:
                    tmp_final_new[list_indx[exp[3]]] = 0

        if pre_check(tmp_final_new, full_key, expression_list):
            return -1, -1

    new_counter = 0
    for indx, tmp in enumerate(tmp_final_new):
        if tmp == -1:
            new_counter += 1

    return tmp_final_new, new_counter


def parse_cnf(args_dict, cnf_file):
    full_key = list(args_dict.keys())
    full_key.sort()
    expressions = []
    with open(cnf_file) as file:
        lines = file.read().split("\n")[8:-4]
        for line in lines:
            args = line.strip().split(" ")[:-1]
            subexpression = ([], [])
            print(args)
            for arg in args:
                if "-" in arg:
                    subexpression[0].append(0)
                else:
                    subexpression[0].append(1)
                subexpression[1].append(int(arg.replace("-", "")) - 1)
            expressions.append(subexpression)

    exp_counter = 0
    expression_list = numpy.full((len(expressions), 7), -1, dtype=numpy.short)
    for exp in expressions:
        exp_keys = copy.copy(exp[1])
        exp_keys.sort()
        tmp_counter = 0
        for exp_k in exp_keys:
            if exp[0][exp[1].index(exp_k)] == 0:
                expression_list[exp_counter][0 + tmp_counter] = 1
            else:
                expression_list[exp_counter][0 + tmp_counter] = 0
            expression_list[exp_counter][3 + tmp_counter] = exp_k
            tmp_counter += 1
        expression_list[exp_counter][6] = 3
        exp_counter += 1

    return expression_list


def get_args():
    parser = argparse.ArgumentParser(
        prog='3sat solver',
        description='Program solves 3sat problem'
    )

    parser.add_argument('-f', '--filename', type=str, default="", help='3sat expression in cnf format')
    parser.add_argument('-c', '--count', type=int, default=30, help='Get number of arguments in expression')
    parser.add_argument('-n', '--num_core', type=int, default=8, help='Number of cores')
    parser.add_argument('-s', '--num_set', type=int, default=8, help='Number of set')
    parser.add_argument('-i', '--initial_args', type=str, default='', help='Initial arguments')
    args = parser.parse_args()
    print("Arguments", args.filename, args.count, args.num_core, args.num_set, args.initial_args)

    return args


def get_args_dict(count):
    args_dict = {}
    for var in ['a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j',
                'k', 'l', 'm', 'n', 'o', 'p', 'r', 's', 't', 'u']:
        for i in range(0, 30):
            args_dict["%s%s" % (var, i)] = 0
            if len(args_dict) == count:
                return  args_dict


def solve_3sat(filename, count, num_set, num_core, initial_args):
    args_dict = get_args_dict(count)
    if filename:
        expression_list = parse_cnf(args_dict, filename)
    else:
        expression_list = gen_3sat_clause(args_dict, 2500) #05)  # 45)
    # print("Expression", expression_list)
    # number_real = test_3sat_real(expression, args_dict)
    # number_real = []
    # final_good = [0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 1, 1]
    # print(calculate_real_clause_list(expression_list, final_good))
    # exit(0)
    if initial_args == '':
        find_final_full(expression_list, args_dict, num_set=num_set,
                        num_core=num_core)
    else:
        find_final_part(expression_list, args_dict, initial_args,
                        num_set=num_set, num_core=num_core)


def main():
    arguments = get_args()
    solve_3sat(arguments.filename, arguments.count, arguments.num_set,
               arguments.num_core, arguments.initial_args)


if __name__ == "__main__":
    main()

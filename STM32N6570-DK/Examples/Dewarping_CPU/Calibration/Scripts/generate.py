#! /usr/bin/env python3

# /*----------------------------------------------------------------------------------------------
#  * Copyright (c) 2025 STMicroelectronics.                                                       
#  * All rights reserved.                                                                         
#  *                                                                                              
#  * This software is licensed under terms that can be found in the LICENSE file in               
#  * the root directory of this software component.                                               
#  * If no LICENSE file comes with this software, it is provided AS-IS.                           
#  *--------------------------------------------------------------------------------------------*/

import argparse
import cv2 as cv
import math
import numpy as np
import os
import re
import sys

import pathlib
import subprocess

LICENSE_HEADER = """/**
 ******************************************************************************
 * @file    %s
 * @author  GPM Application Team
 * @brief   Mapping parameters header
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

"""

WRAP_VALUE = 16

def display_img(img):
    cv.imshow('Image', img)
    cv.waitKey(0)
    cv.destroyAllWindows()

def init_mesh(img):
    h, w = img.shape
    rect = (0, 0, w, h)
    subdiv  = cv.Subdiv2D(rect);
    corners = [(0, 0), (0, h - 1), (w - 1, 0), (w - 1, h - 1)]
    subdiv.insert(corners)

    return subdiv

def get_triangle_range(t):
    x_min = min(t[0::2])
    x_max = max(t[0::2])
    y_min = min(t[1::2])
    y_max = max(t[1::2])

    return int(x_min), int(x_max), int(y_min), int(y_max)

def cross_product(x1, y1, x2, y2, x3, y3):
    return (x1 - x3) * (y2 - y3) - (x2 - x3) * (y1 - y3)

def is_point_inside_triangle(t, x, y):
    d1 = cross_product(x, y, t[0], t[1], t[2], t[3])
    d2 = cross_product(x, y, t[2], t[3], t[4], t[5])
    d3 = cross_product(x, y, t[4], t[5], t[0], t[1])

    has_neg = d1 < 0 or d2 < 0 or d3 < 0
    has_pos = d1 > 0 or d2 > 0 or d3 > 0

    return not (has_neg and has_pos)

def get_points_in_triangle(t):
    x_min, x_max, y_min, y_max = get_triangle_range(t)
    pts = []
    for y in range(y_min, y_max + 1):
        for x in range(x_min, x_max + 1):
            if is_point_inside_triangle(t, x, y):
                pts.append((x, y))

    return pts

def build_interpolator(t, mapx, mapy):
    t = [int(v) for v in t]
    x1, y1, x2, y2, x3, y3 = t
    det = (y2 - y3) * (x1 - x3) + (x3 - x2) * (y1 - y3)
    z1 = (mapx[y1][x1], mapy[y1][x1])
    z2 = (mapx[y2][x2], mapy[y2][x2])
    z3 = (mapx[y3][x3], mapy[y3][x3])

    def inter(x, y):
        u = ((y2 - y3) * (x - x3) + (x3 - x2) * (y - y3)) / det
        v = ((y3 - y1) * (x - x3) + (x1 - x3) * (y - y3)) / det

        z_x = (1 - u -v) * z3[0] + u * z1[0] + v * z2[0]
        z_y = (1 - u -v) * z3[1] + u * z1[1] + v * z2[1]

        return z_x, z_y

    return inter

def get_square_d(x1, y1, x2, y2):
    return pow(x2 - x1, 2) + pow(y2 - y1, 2)

def get_stats(pts, mapx, mapy, map_xy_inter):
    max_diff = 0
    rms = 0
    for x, y in pts:
        mapx_e = mapx[y][x]
        mapy_e = mapy[y][x]
        mapx_c, mapy_c = map_xy_inter(x, y)
        d = get_square_d(mapx_e, mapy_e, mapx_c, mapy_c)
        max_diff = max(max_diff, d)
        rms += d

    return math.sqrt(rms / len(pts)), math.sqrt(max_diff)

def cost(t, mapx, mapy):
    pts_in_t = get_points_in_triangle(t)
    map_xy_inter = build_interpolator(t, mapx, mapy)
    rms, max_diff = get_stats(pts_in_t, mapx, mapy, map_xy_inter)

    #print(t, " cost => ", rms, " ", max_diff)

    return max_diff

def triangle_split(t):
    x1, y1, x2, y2, x3, y3 = t

    l12 = pow(x2 - x1, 2) + pow(y2 - y1, 2)
    l13 = pow(x3 - x1, 2) + pow(y3 - y1, 2)
    l23 = pow(x2 - x3, 2) + pow(y2 - y3, 2)
    length = [l12, l13, l23]
    idx = length.index(max(length))

    if idx == 0:
        return (int((x1 + x2) / 2), int((y1 + y2) / 2))
    if idx == 1:
        return (int((x1 + x3) / 2), int((y1 + y3) / 2))
    if idx == 2:
        return (int((x3 + x2) / 2), int((y3 + y2) / 2))

    assert False

def compute_new_points(triangles, cost_treshold, mapx, mapy):
    pts = []

    split_triangles = 0
    max_cost = 0
    for t in triangles:
        cost_for_t = cost(t, mapx, mapy)
        max_cost = max(max_cost, cost_for_t)
        if cost_for_t <= cost_treshold:
            continue

        split_triangles += 1
        pts.append(triangle_split(t))

    print(" Remain ", split_triangles, " / ", len(triangles), " / max cost is ", max_cost)

    return pts

def draw_triangle(img, t):
    x1, y1, x2, y2, x3, y3 = t

    cv.line(img, (int(x1), int(y1)), (int(x2), int(y2)), (255,255,255))
    cv.line(img, (int(x1), int(y1)), (int(x3), int(y3)), (255,255,255))
    cv.line(img, (int(x2), int(y2)), (int(x3), int(y3)), (255,255,255))

def draw_mesh(mesh, shape):
    h, w = shape
    img = np.zeros([h, w], dtype=np.uint8)

    for t in mesh.getTriangleList():
        #print(surface(t))
        draw_triangle(img, t)

    display_img(img)

def draw_maxy_gap(mesh, mapx, mapy, cost_treshold):
    h, w = mapx.shape
    img = np.zeros([h, w], dtype=np.uint8)

    for t in mesh.getTriangleList():
        pts_in_t = get_points_in_triangle(t)
        map_xy_inter = build_interpolator(t, mapx, mapy)
        for x, y in pts_in_t:
            mapx_e = mapx[y][x]
            mapy_e = mapy[y][x]
            mapx_c, mapy_c = map_xy_inter(x, y)
            d = math.sqrt(get_square_d(mapx_e, mapy_e, mapx_c, mapy_c))
            d = 255 * d / cost_treshold
            img[y][x] = int(d)

    for t in mesh.getTriangleList():
        #print(surface(t))
        draw_triangle(img, t)

    display_img(img)

def generate_vertex_data(mapx, mapy, cost_treshold, display_mesh):
    mesh = init_mesh(mapx)
    i = 1
    for i in range(100):
        print("iteration ", i)
        new_points = compute_new_points(mesh.getTriangleList(), cost_treshold, mapx, mapy)
        if not new_points:
            break
        mesh.insert(new_points)
        i += 1

    print("exit after %d iterations and got %d triangles" %(i, len(mesh.getTriangleList())))
    if display_mesh:
        draw_mesh(mesh, mapx.shape)
        draw_maxy_gap(mesh, mapx, mapy, cost_treshold)

    triangles = mesh.getTriangleList()
    vertices = []
    for t in triangles:
        vertices.append((t[0], t[1]))
        vertices.append((t[2], t[3]))
        vertices.append((t[4], t[5]))
    vertices = list(set(vertices))

    tri_idx = []
    for t in triangles:
        i0 = vertices.index((t[0], t[1]))
        i1 = vertices.index((t[2], t[3]))
        i2 = vertices.index((t[4], t[5]))
        tri_idx.append((i0, i1, i2))

    uv = [(mapx[int(e[1])][int(e[0])], mapy[int(e[1])][int(e[0])]) for e in vertices]

    return vertices, uv, tri_idx

def git_get_version():
    location = pathlib.Path( __file__ ).absolute().parent
    cmd = ["git", "--no-pager", "describe", "--tags", "--always", "--dirty"]
    ret = subprocess.run(cmd, capture_output = True, cwd = location)

    return ret.stdout.decode().strip()

def find_dimensions(l):
    r, c = l.split()

    return int(r), int(c)

def read_mapxy(map_filename):
    with open(map_filename, "rt") as f:
        lines = f.readlines()
        lines = [l.strip() for l in lines]
        lines = [l for l in lines if l and l[0] != '/']

        # find dimensions
        r, c = find_dimensions(lines[0])
        assert r *c == len(lines[1:])

        # create and fill arrays
        mapx = np.empty((r * c))
        mapy = np.empty((r * c))
        for (i, l) in enumerate(lines[1:]):
            y, x = l.split()
            mapx[i] = float(x)
            mapy[i] = float(y)

    return mapx.reshape((r, c)), mapy.reshape((r, c))

def generate_spare_float(f, vertices, uv, tri_idx):
    f.write("const int vertices[%d][2] = {\n" % (len(vertices)))
    cnt = 0
    for v in vertices:
        if cnt % WRAP_VALUE == 0:
            f.write("  ")
        f.write("{%d, %d}," % (v[0], v[1]))
        if cnt % WRAP_VALUE == WRAP_VALUE - 1:
            f.write('\n')
        cnt += 1
    f.write("\n};\n\n")

    f.write("const float uv[%d][2] = {\n" % (len(uv)))
    cnt = 0
    for v in uv:
        if cnt % WRAP_VALUE == 0:
            f.write("  ")
        f.write("{%f, %f}," % (v[0], v[1]))
        if cnt % WRAP_VALUE == WRAP_VALUE - 1:
            f.write('\n')
        cnt += 1
    f.write("\n};\n\n")

    f.write("const int tri_idx[%d][3] = {\n" % (len(tri_idx) + 1))
    cnt = 0
    for v in tri_idx:
        if cnt % WRAP_VALUE == 0:
            f.write("  ")
        f.write("{%d, %d, %d}," % (v[0], v[1], v[2]))
        if cnt % WRAP_VALUE == WRAP_VALUE - 1:
            f.write('\n')
        cnt += 1
    f.write("{-1, -1, -1},")
    f.write("\n};\n\n")

def generate_dense_float(f, mapx, mapy):
    f.write("const float mapxy_float[%d][%d][2] = {\n" % (mapx.shape[0], mapx.shape[1]))
    for r in range(mapx.shape[0]):
        f.write("// Line %d\n" % r)
        f.write("{\n")
        cnt = 0
        for c in range(mapx.shape[1]):
            if cnt % WRAP_VALUE == 0:
                f.write("  ")
            f.write("{%f, %f}," % (mapy[r][c], mapx[r][c]))
            if cnt % WRAP_VALUE == WRAP_VALUE - 1:
                f.write('\n')
            cnt += 1
        f.write("},\n")
    f.write("};\n")

def generate_dense_fixed_point_12_4(f, mapx, mapy, is_swap):
    f.write("const uint16_t mapxy_fp_12_4%s[%d][%d][2] = {\n" % ("_swap" if is_swap else "", mapx.shape[0], mapx.shape[1]))
    for r in range(mapx.shape[0]):
        f.write("// Line %d\n" % r)
        f.write("{\n")
        cnt = 0
        for c in range(mapx.shape[1]):
            if cnt % WRAP_VALUE == 0:
                f.write("  ")
            mapy_fp = int(mapy[r][c] * 16) & 0xffff
            mapx_fp = int(mapx[r][c] * 16) & 0xffff
            if is_swap:
                f.write("{0x%04x, 0x%04x}," % (mapx_fp, mapy_fp))
            else:
                f.write("{0x%04x, 0x%04x}," % (mapy_fp, mapx_fp))
            if cnt % WRAP_VALUE == WRAP_VALUE - 1:
                f.write('\n')
            cnt += 1
        f.write("},\n")
    f.write("};\n")

def generate_header(f, args):
    f.write(LICENSE_HEADER % (os.path.basename(args.output_map_filename)))
    f.write("/* autogenerated file by generate.py (%s) */\n" % git_get_version())
    f.write("/* args : %s */\n" % " ".join(sys.argv[1:]))
    args = vars(args)
    for a in args:
        f.write("/* %s: %s */\n" % (a, args[a]))
    f.write("\n")

def generate_map_file(filename, mapx, mapy, vertices, uv, tri_idx, args):
    with open(filename, "wt") as f:
        generate_header(f, args)
        generate_spare_float(f, vertices, uv, tri_idx)
        generate_dense_float(f, mapx, mapy)
        generate_dense_fixed_point_12_4(f, mapx, mapy, False)
        generate_dense_fixed_point_12_4(f, mapx, mapy, True)

def main(args):
    #print(args)

    # read source map file
    mapx, mapy = read_mapxy(args.input_map_filename)

    # generate sparse tables
    vertices, uv, tri_idx = generate_vertex_data(mapx, mapy, args.cost_threshold, args.display)

    # write c file
    generate_map_file(args.output_map_filename, mapx, mapy, vertices, uv, tri_idx, args)

def parse_args():
    parser = argparse.ArgumentParser()

    parser.add_argument('input_map_filename', help="input float dense map file output by calibrate.py script")
    parser.add_argument('output_map_filename', help="output dense map that contains different mode")
    parser.add_argument('-t', '--cost-threshold', type=float, default=10)
    parser.add_argument('-d', '--display', action='store_true', help='display mesh')

    return parser.parse_args()

if __name__ == '__main__':
    sys.exit(main(parse_args()))

#ifndef DRAW_PATH_H
#define DRAW_PATH_H

#include "zf_common_headfile.h"

// 定义绘图参数结构体
typedef struct {
    double origin_lon;      // 原点经度
    double origin_lat;      // 原点纬度
    uint16_t prev_x;        // 前一个点的屏幕X坐标
    uint16_t prev_y;        // 前一个点的屏幕Y坐标
    uint8_t is_first_point; // 是否是第一个点
    float scale;            // 缩放比例 (像素/米)

    // 新增：动态缩放参数
    double min_lon;         // 最小经度
    double max_lon;         // 最大经度
    double min_lat;         // 最小纬度
    double max_lat;         // 最大纬度
} PathDrawer;

// 函数声明
void path_drawer_init(PathDrawer *drawer);
void draw_gps_point(PathDrawer *drawer, double lon, double lat);
void draw_gps_path(PathDrawer *drawer, double *lon_array, double *lat_array, uint16_t num_points);
double degrees_to_meters_lon(double lon_diff, double lat);
double degrees_to_meters_lat(double lat_diff);
extern PathDrawer path_drawer;

void Select_Point(PathDrawer *drawer, double lon, double lat);

// 新增：动态缩放功能
void calculate_path_bounds(PathDrawer *drawer, double *lon_array, double *lat_array, uint16_t num_points);
void auto_adjust_scale(PathDrawer *drawer);

// 新增函数声明
void draw_direction_line(float yaw_angle); // 绘制方向线函数
void auto_adjust_path_to_rectangle(double *lat_array, double *lon_array, uint16_t num_points, float yaw_angle);
void auto_adjust_Task2(double *lat_array, double *lon_array,
                       uint16_t num_points, double yaw_angle, double length_ck, double length_x);
extern double get_two_points_distance(double latitude1, double longitude1, double latitude2, double longitude2);
extern double get_two_points_azimuth(double latitude1, double longitude1, double latitude2, double longitude2);
void calculate_point_by_azimuth(double lat, double lon, double distance, double azimuth, double *new_lat, double *new_lon);

// 在文件末尾添加以下声明（在 #endif 之前）
void calculate_foot_point_gps(
    double P_lat, double P_lon,
    double A_lat, double A_lon,
    double B_lat, double B_lon,
    double *foot_lat, double *foot_lon
);
void align_points_to_parallel_line(
    double *lat_array, double *lon_array,
    uint16_t num_points, double yaw_angle
);
#endif // DRAW_PATH_H

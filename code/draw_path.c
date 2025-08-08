#include "draw_path.h"
#include <math.h>
#include <float.h>
#include <string.h>

#define M_PI 3.14159265358979323846
#define EARTH_RADIUS 6371000.0
#define WGS84_A 6378137.0             // WGS84 椭球体长半轴 (m)
#define WGS84_F (1.0 / 298.257223563) // WGS84 扁率
#define WGS84_B (WGS84_A * (1 - WGS84_F)) // 短半轴

#define DEG_TO_RAD (M_PI / 180.0)
#define RAD_TO_DEG (180.0 / M_PI)


// 屏幕尺寸定义
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 160
#define SCREEN_CENTER_X (SCREEN_WIDTH / 2)
#define SCREEN_CENTER_Y (SCREEN_HEIGHT / 2)

PathDrawer path_drawer;

// 初始化路径绘制器
void path_drawer_init(PathDrawer *drawer) {
    drawer->origin_lon = 0.0;
    drawer->origin_lat = 0.0;
    drawer->prev_x = 0;
    drawer->prev_y = 0;
    drawer->is_first_point = 1;
    drawer->scale = 1.0;

    // 初始化边界值
    drawer->min_lon = DBL_MAX;
    drawer->max_lon = -DBL_MAX;
    drawer->min_lat = DBL_MAX;
    drawer->max_lat = -DBL_MAX;

    tft180_set_color(RGB565_RED, RGB565_WHITE);
    tft180_clear();
}

// 计算路径的经纬度边界
void calculate_path_bounds(PathDrawer *drawer, double *lon_array, double *lat_array, uint16_t num_points) {
    if (num_points == 0) return;

    // 重置边界值
    drawer->min_lon = DBL_MAX;
    drawer->max_lon = -DBL_MAX;
    drawer->min_lat = DBL_MAX;
    drawer->max_lat = -DBL_MAX;

    // 计算最小/最大经纬度
    for (uint16_t i = 0; i < num_points; i++) {
        if (lon_array[i] < drawer->min_lon) drawer->min_lon = lon_array[i];
        if (lon_array[i] > drawer->max_lon) drawer->max_lon = lon_array[i];
        if (lat_array[i] < drawer->min_lat) drawer->min_lat = lat_array[i];
        if (lat_array[i] > drawer->max_lat) drawer->max_lat = lat_array[i];
    }
}

// 自动调整缩放比例和原点
void auto_adjust_scale(PathDrawer *drawer) {
    if (drawer->min_lon > drawer->max_lon) return;

    // 1. 计算中心点作为原点
    drawer->origin_lon = (drawer->min_lon + drawer->max_lon) / 2.0;
    drawer->origin_lat = (drawer->min_lat + drawer->max_lat) / 2.0;

    // 2. 计算最大距离（米）
    double max_x_meters = degrees_to_meters_lon(drawer->max_lon - drawer->min_lon, drawer->origin_lat);
    double max_y_meters = degrees_to_meters_lat(drawer->max_lat - drawer->min_lat);

    // 3. 计算所需缩放比例（留10%边界）
    double scale_x = (SCREEN_WIDTH * 0.9) / max_x_meters;
    double scale_y = (SCREEN_HEIGHT * 0.9) / max_y_meters;

    // 4. 取较小比例确保所有点都在屏幕内
    drawer->scale = (scale_x < scale_y) ? scale_x : scale_y;

    // 5. 设置最小缩放比例
    if (drawer->scale < 1.0) drawer->scale = 1.0;
}

// 将经度差（度）转换为东向距离（米）
double degrees_to_meters_lon(double lon_diff, double lat) {
    return lon_diff * DEG_TO_RAD * EARTH_RADIUS * cos(lat * DEG_TO_RAD);
}

// 将纬度差（度）转换为北向距离（米）
double degrees_to_meters_lat(double lat_diff) {
    return lat_diff * DEG_TO_RAD * EARTH_RADIUS;
}

// 将东向距离（米）转换为经度差（度）
double meters_to_degrees_lon(double meters, double ref_lat) {
    if (fabs(cos(ref_lat * DEG_TO_RAD)) < 1e-6) {
        // 避免在极点附近除以零
        return meters / (DEG_TO_RAD * EARTH_RADIUS);
    }
    return meters / (DEG_TO_RAD * EARTH_RADIUS * cos(ref_lat * DEG_TO_RAD));
}

// 将北向距离（米）转换为纬度差（度）
double meters_to_degrees_lat(double meters) {
    return meters / (DEG_TO_RAD * EARTH_RADIUS);
}
// 绘制单个GPS点
void draw_gps_point(PathDrawer *drawer, double lon, double lat) {
    double x_meters, y_meters;
    int16_t screen_x, screen_y;

    // 计算经纬度差值并转换为米
    x_meters = degrees_to_meters_lon(lon - drawer->origin_lon, drawer->origin_lat);
    y_meters = degrees_to_meters_lat(lat - drawer->origin_lat);

    // 转换为屏幕坐标
    screen_x = SCREEN_CENTER_X + (int16_t)(x_meters * drawer->scale);
    screen_y = SCREEN_CENTER_Y - (int16_t)(y_meters * drawer->scale);

    // 边界检查
    if (screen_x < 0) screen_x = 0;
    if (screen_x >= SCREEN_WIDTH) screen_x = SCREEN_WIDTH - 1;
    if (screen_y < 0) screen_y = 0;
    if (screen_y >= SCREEN_HEIGHT) screen_y = SCREEN_HEIGHT - 1;

    if (drawer->is_first_point) {
        drawer->is_first_point = 0;
        tft180_draw_point(screen_x, screen_y, RGB565_RED);
    } else {
        tft180_draw_line(drawer->prev_x, drawer->prev_y, screen_x, screen_y, RGB565_RED);
    }

    drawer->prev_x = screen_x;
    drawer->prev_y = screen_y;
}

// 绘制整个GPS路径
void draw_gps_path(PathDrawer *drawer, double *lon_array, double *lat_array, uint16_t num_points) {
    if (num_points == 0) return;

    calculate_path_bounds(drawer, lon_array, lat_array, num_points);
    auto_adjust_scale(drawer);

    tft180_set_color(RGB565_RED, RGB565_WHITE);
    tft180_clear();
    drawer->prev_x = SCREEN_CENTER_X;
    drawer->prev_y = SCREEN_CENTER_Y;
    drawer->is_first_point = 1;

    for (uint16_t i = 0; i < num_points; i++) {
        draw_gps_point(drawer, lon_array[i], lat_array[i]);
        system_delay_ms(10);
    }
}

void Select_Point(PathDrawer *drawer, double lon, double lat) {
    double x_meters, y_meters;
    int16_t screen_x, screen_y;

    x_meters = degrees_to_meters_lon(lon - drawer->origin_lon, drawer->origin_lat);
    y_meters = degrees_to_meters_lat(lat - drawer->origin_lat);

    screen_x = SCREEN_CENTER_X + (int16_t)(x_meters * drawer->scale);
    screen_y = SCREEN_CENTER_Y - (int16_t)(y_meters * drawer->scale);

    if (screen_x < 0) screen_x = 0;
    if (screen_x >= SCREEN_WIDTH) screen_x = SCREEN_WIDTH - 1;
    if (screen_y < 0) screen_y = 0;
    if (screen_y >= SCREEN_HEIGHT) screen_y = SCREEN_HEIGHT - 1;

    int16_t size = 4;
    tft180_draw_line(
        (screen_x - size < 0) ? 0 : screen_x - size,
        screen_y,
        (screen_x + size >= SCREEN_WIDTH) ? SCREEN_WIDTH - 1 : screen_x + size,
        screen_y,
        RGB565_BLUE
    );

    tft180_draw_line(
        screen_x,
        (screen_y - size < 0) ? 0 : screen_y - size,
        screen_x,
        (screen_y + size >= SCREEN_HEIGHT) ? SCREEN_HEIGHT - 1 : screen_y + size,
        RGB565_BLUE
    );

    tft180_draw_point(screen_x, screen_y, RGB565_BLUE);
}

// 根据方位角和距离计算新点（修正版）
void calculate_point_by_azimuth(double lat1_deg, double lon1_deg,
                              double distance, double azimuth_deg,
                              double *lat2_deg, double *lon2_deg) {
    double a = WGS84_A;
    double b = WGS84_B;
    double f = WGS84_F;

    double alpha1 = azimuth_deg * DEG_TO_RAD;
    double sinAlpha1 = sin(alpha1);
    double cosAlpha1 = cos(alpha1);

    double phi1 = lat1_deg * DEG_TO_RAD;
    double sinU1 = sin(phi1) * (1 - f);
    double cosU1 = cos(phi1);
    double U1 = atan2(sinU1, cosU1);

    sinU1 = sin(U1);
    cosU1 = cos(U1);

    double sigma1 = atan2(tan(U1), cosAlpha1);
    double sinAlpha = cosU1 * sinAlpha1;
    double cosSqAlpha = 1 - sinAlpha * sinAlpha;
    double uSq = cosSqAlpha * (a * a - b * b) / (b * b);

    double A = 1 + uSq / 16384 * (4096 + uSq * (-768 + uSq * (320 - 175 * uSq)));
    double B = uSq / 1024 * (256 + uSq * (-128 + uSq * (74 - 47 * uSq)));

    double sigma = distance / (b * A);
    double sigmaP, cos2SigmaM, sinSigma, cosSigma, deltaSigma;

    int iterations = 0;
    do {
        cos2SigmaM = cos(2 * sigma1 + sigma);
        sinSigma = sin(sigma);
        cosSigma = cos(sigma);
        deltaSigma = B * sinSigma *
            (cos2SigmaM + B / 4 *
            (cosSigma * (-1 + 2 * cos2SigmaM * cos2SigmaM) -
             B / 6 * cos2SigmaM * (-3 + 4 * sinSigma * sinSigma) *
             (-3 + 4 * cos2SigmaM * cos2SigmaM)));

        sigmaP = sigma;
        sigma = distance / (b * A) + deltaSigma;
    } while (fabs(sigma - sigmaP) > 1e-12 && ++iterations < 100);

    double tmp = sinU1 * sinSigma - cosU1 * cosSigma * cosAlpha1;
    double phi2 = atan2(sinU1 * cosSigma + cosU1 * sinSigma * cosAlpha1,
                        (1 - f) * sqrt(sinAlpha * sinAlpha + tmp * tmp));
    double lambda = atan2(sinSigma * sinAlpha1,
                          cosU1 * cosSigma - sinU1 * sinSigma * cosAlpha1);

    double C = f / 16 * cosSqAlpha * (4 + f * (4 - 3 * cosSqAlpha));
    double L = lambda - (1 - C) * f * sinAlpha *
        (sigma + C * sinSigma * (cos2SigmaM + C * cosSigma *
        (-1 + 2 * cos2SigmaM * cos2SigmaM)));

    double lon2 = lon1_deg + L * RAD_TO_DEG;

    // 规范化经度 [-180, 180]
    if (lon2 > 180.0) lon2 -= 360.0;
    else if (lon2 < -180.0) lon2 += 360.0;

    *lat2_deg = phi2 * RAD_TO_DEG;
    *lon2_deg = lon2;
}


//// 自动修正路径为矩形布局，第二条边长度不用置信区间估计
//void auto_adjust_path_to_rectangle(double *lat_array, double *lon_array,
//                                   uint16_t num_points, float yaw_angle)
//{
//    //该数组存的是第i个点和第i-1个点的距离
//    double distances[50]={0.0};
//    //该数组存的是第i个点和第i-1个点的方位角与yaw_angle的差值
//    double azimuth_def[50]={0.0f};
//    //该数组存的是第i个点和第i-1个点的修正后的方位角
//    double new_azimuth[50]={0.0f};
//    for(int i=1;i<num_points;i++)
//    {
//        azimuth_def[i]=get_two_points_azimuth(
//                lat_array[i-1], lon_array[i-1],
//                lat_array[i], lon_array[i]
//            );
//        if(azimuth_def[i]>180.0f)
//            azimuth_def[i]-=360.0f;
//        azimuth_def[i]=azimuth_def[i]-yaw_angle;
//
//        if (azimuth_def[i] > 180.0f) {
//             azimuth_def[i] -= 360.0f;
//         } else if (azimuth_def[i] < -180.0f) {
//             azimuth_def[i] += 360.0f;
//         }
//
//        distances[i]=get_two_points_distance(
//                lat_array[i-1], lon_array[i-1],
//                lat_array[i], lon_array[i]
//            );
//    }
//    //获取第i个点和第i-1个点的修正后的方位角
//    for(int i=1;i<num_points;i++)
//    {
//        if(fabs(azimuth_def[i])<45.0f)
//            new_azimuth[i]=yaw_angle;
//        else if(90.0f>azimuth_def[i] && azimuth_def[i]>45.0f)
//            new_azimuth[i]=yaw_angle+90.0f;
//        else if(-45.0f>azimuth_def[i] && azimuth_def[i]>-90.0f)
//            new_azimuth[i]=yaw_angle-90.0f;
//        else
//            new_azimuth[i]=yaw_angle+180.0f;
//    }
//    for(int i=1;i<num_points;i++)
//    {
//        if(new_azimuth[i]>180.0f)
//            new_azimuth[i]-=360.0f;
//        else if(new_azimuth[i]<-180.0f)
//            new_azimuth[i]+=360.0f;
//    }
//
//    // 3. 链式修正：从第二个点开始，依次修正每个点
//    for (int i = 1; i < num_points; i++) {
//        double new_lat, new_lon;
//
//        // 基于前一个修正后的点计算新位置
//        calculate_point_by_azimuth(
//            lat_array[i-1],  // 前一个点（可能已修正）
//            lon_array[i-1],
//            distances[i],    // 原始距离
//            new_azimuth[i],  // 修正后的方位角
//            &new_lat,
//            &new_lon
//        );
//
//        // 更新当前点坐标
//        lat_array[i] = new_lat;
//        lon_array[i] = new_lon;
//    }
//}

// 自动修正路径为矩形布局，第二条边长度用置信区间估计
void auto_adjust_path_to_rectangle(double *lat_array, double *lon_array,
                                   uint16_t num_points, float yaw_angle)
{
    BEEP_on();
    // 1. 计算原始距离和方位角
    double distances[50] = {0.0};
    double azimuth_def[50] = {0.0f};
    double new_azimuth[50] = {0.0f};

    for(int i = 1; i < num_points; i++)
    {
        // 计算方位角差值
        azimuth_def[i] = get_two_points_azimuth(
            lat_array[i-1], lon_array[i-1],
            lat_array[i], lon_array[i]
        );
        if(azimuth_def[i] > 180.0f)
            azimuth_def[i] -= 360.0f;
        azimuth_def[i] = azimuth_def[i] - yaw_angle;

        // 计算原始距离
        distances[i] = get_two_points_distance(
            lat_array[i-1], lon_array[i-1],
            lat_array[i], lon_array[i]
        );
    }

    // 2. 计算修正后的方位角
    for(int i = 1; i < num_points; i++)
    {
        if(fabs(azimuth_def[i]) < 45.0f)
            new_azimuth[i] = yaw_angle;
        else if(135.0f > azimuth_def[i] && azimuth_def[i] > 45.0f)
            new_azimuth[i] = yaw_angle + 90.0f;
        else if(-45.0f > azimuth_def[i] && azimuth_def[i] > -135.0f)
            new_azimuth[i] = yaw_angle - 90.0f;
        else
            new_azimuth[i] = yaw_angle + 180.0f;

        if(new_azimuth[i] > 180.0f)
            new_azimuth[i] -= 360.0f;
        else if(new_azimuth[i] < -180.0f)
            new_azimuth[i] += 360.0f;
    }

    if (task == course_three)
    {
        distances[6]=outCross_distance;
    }

    // 4. 链式修正点坐标
    for (int i = 1; i < num_points; i++) {
        double new_lat, new_lon;
        calculate_point_by_azimuth(
            lat_array[i-1], lon_array[i-1],
            distances[i], new_azimuth[i],
            &new_lat, &new_lon
        );
        lat_array[i] = new_lat;
        lon_array[i] = new_lon;
    }
}
// 绘制方向线
void draw_direction_line(float yaw_angle) {
    // 将导航航向角转换为数学坐标系角度
    float math_angle = yaw_angle - 90.0f;

    if(math_angle < -180.0f) math_angle += 360.0f;
    if(math_angle > 180.0f) math_angle -= 360.0f;

    float angle_rad = math_angle * DEG_TO_RAD;
    float dx = cos(angle_rad);
    float dy = sin(angle_rad);

    float t;
    float x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    int intersections_found = 0;

    if(fabs(dx) > 0.001) {
        t = -SCREEN_CENTER_X / dx;
        float ty1 = SCREEN_CENTER_Y + dy * t;

        t = (SCREEN_WIDTH - 1 - SCREEN_CENTER_X) / dx;
        float ty2 = SCREEN_CENTER_Y + dy * t;

        if(ty1 >= 0 && ty1 < SCREEN_HEIGHT) {
            x1 = 0;
            y1 = ty1;
            x2 = SCREEN_WIDTH - 1;
            y2 = ty2;
            intersections_found = 1;
        }
    }

    if(!intersections_found && fabs(dy) > 0.001) {
        t = -SCREEN_CENTER_Y / dy;
        float tx1 = SCREEN_CENTER_X + dx * t;

        t = (SCREEN_HEIGHT - 1 - SCREEN_CENTER_Y) / dy;
        float tx2 = SCREEN_CENTER_X + dx * t;

        if(tx1 >= 0 && tx1 < SCREEN_WIDTH) {
            x1 = tx1;
            y1 = 0;
            x2 = tx2;
            y2 = SCREEN_HEIGHT - 1;
            intersections_found = 1;
        }
    }

    if(!intersections_found) {
        if(fabs(dx) > fabs(dy)) {
            x1 = 0;
            x2 = SCREEN_WIDTH - 1;
            y1 = y2 = SCREEN_CENTER_Y;
        } else {
            y1 = 0;
            y2 = SCREEN_HEIGHT - 1;
            x1 = x2 = SCREEN_CENTER_X;
        }
    }

    x1 = (x1 < 0) ? 0 : (x1 > SCREEN_WIDTH - 1) ? SCREEN_WIDTH - 1 : x1;
    y1 = (y1 < 0) ? 0 : (y1 > SCREEN_HEIGHT - 1) ? SCREEN_HEIGHT - 1 : y1;
    x2 = (x2 < 0) ? 0 : (x2 > SCREEN_WIDTH - 1) ? SCREEN_WIDTH - 1 : x2;
    y2 = (y2 < 0) ? 0 : (y2 > SCREEN_HEIGHT - 1) ? SCREEN_HEIGHT - 1 : y2;

    tft180_draw_line((uint16_t)x1, (uint16_t)y1, (uint16_t)x2, (uint16_t)y2, RGB565_BLUE);
}
////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
// 计算点P在直线AB上的垂点
void calculate_foot_point(
    double Px, double Py, // 给定点的屏幕坐标
    double Ax, double Ay, // 直线起点坐标（来自draw_direction_line）
    double Bx, double By, // 直线终点坐标（来自draw_direction_line）
    double *foot_x, double *foot_y // 输出的垂点坐标
) {
    // 计算向量AB
    double ABx = Bx - Ax;
    double ABy = By - Ay;

    // 计算向量AP
    double APx = Px - Ax;
    double APy = Py - Ay;

    // 计算AB的模平方
    double AB_squared = ABx * ABx + ABy * ABy;

    // 计算投影长度 (AP · AB) / |AB|^2
    double t = (APx * ABx + APy * ABy) / AB_squared;

    // 计算垂足坐标
    *foot_x = Ax + t * ABx;
    *foot_y = Ay + t * ABy;
}

//void auto_adjust_Task2(double *lat_array, double *lon_array,
//                       uint16_t num_points, double yaw_angle, double length_ck, double length_x)
//{
//    double dis_each;//每个点与起点距离;
//    double lat_bias,lon_bias;
//    double angle_bias;
//    draw_direction_line(yaw_angle);
//    for(int i = 1; i<num_points; i+=2)
//    {
//        if(i == (num_points+1) / 2 || i == (num_points+1) / 2 - 1)
//            continue;
//        dis_each = get_two_points_distance(lat_array[0], lon_array[0], lat_array[i], lon_array[i]);
//        angle_bias = get_two_points_azimuth(lat_array[0], lon_array[0], lat_array[i], lon_array[i]);
//        angle_bias = angle_bias > 180 ? angle_bias-360:angle_bias;
//        lat_bias = meters_to_degrees_lat(dis_each * tan(angle_bias - yaw_angle) * sin(angle_bias));
//        lon_bias = meters_to_degrees_lon(dis_each * tan(angle_bias - yaw_angle) * cos(angle_bias),lon_array[i]);
//        lat_array[i] += lat_bias;
//        lon_array[i] -= lon_bias;
//    }
//
//}
// 添加以下函数实现（放在 auto_adjust_Task2 函数之前）
void align_points_to_parallel_line(
    double *lat_array, double *lon_array,
    uint16_t num_points, double yaw_angle
) {
    if (num_points < 2) return;

    const double start_lat = lat_array[0];
    const double start_lon = lon_array[0];

    // 计算方向线的垂直方向（yaw_angle + 90度）
    double perpendicular_angle = yaw_angle + 90.0;
    if (perpendicular_angle > 360.0) perpendicular_angle -= 360.0;

    // 计算每个点到方向线的垂直偏移
    for (int i = 1; i < num_points; i++) {
        // 1. 计算当前点相对于起点的偏移（米）
        double delta_x = degrees_to_meters_lon(lon_array[i] - start_lon, start_lat);
        double delta_y = degrees_to_meters_lat(lat_array[i] - start_lat);

        // 2. 计算点在方向线垂直方向上的分量
        double angle_rad = perpendicular_angle * DEG_TO_RAD;
        double proj_length = delta_x * cos(angle_rad) + delta_y * sin(angle_rad);

        // 3. 计算新点位置（保持与方向线的垂直距离不变）
        double new_x = proj_length * cos(angle_rad);
        double new_y = proj_length * sin(angle_rad);

        // 4. 转换回经纬度坐标
        lon_array[i] = start_lon + meters_to_degrees_lon(new_x, start_lat);
        lat_array[i] = start_lat + meters_to_degrees_lat(new_y);
    }
}
void calculate_foot_point_gps(
    double P_lat, double P_lon,  // 目标点
    double A_lat, double A_lon,  // 直线起点
    double B_lat, double B_lon,  // 直线终点
    double *foot_lat, double *foot_lon  // 输出垂足
) {
    // 1. 将GPS坐标转换为平面坐标（米）
    double A_x = degrees_to_meters_lon(A_lon - A_lon, A_lat); // 相对于A点
    double A_y = degrees_to_meters_lat(A_lat - A_lat);

    double B_x = degrees_to_meters_lon(B_lon - A_lon, A_lat);
    double B_y = degrees_to_meters_lat(B_lat - A_lat);

    double P_x = degrees_to_meters_lon(P_lon - A_lon, P_lat);
    double P_y = degrees_to_meters_lat(P_lat - A_lat);

    // 2. 计算向量
    double AP_x = P_x - A_x;
    double AP_y = P_y - A_y;
    double AB_x = B_x - A_x;
    double AB_y = B_y - A_y;

    // 3. 计算投影系数
    double ab2 = AB_x * AB_x + AB_y * AB_y;
    if (ab2 < 1e-6) {  // 直线长度为0
        *foot_lat = A_lat;
        *foot_lon = A_lon;
        return;
    }

    double t = (AP_x * AB_x + AP_y * AB_y) / ab2;

    // 4. 计算垂足平面坐标
    double foot_x = A_x + t * AB_x;
    double foot_y = A_y + t * AB_y;

    // 5. 转换回GPS坐标（相对于A点）
    double foot_lon_offset = meters_to_degrees_lon(foot_x, A_lat);
    double foot_lat_offset = meters_to_degrees_lat(foot_y);

    *foot_lon = A_lon + foot_lon_offset;
    *foot_lat = A_lat + foot_lat_offset;
}
//void auto_adjust_Task2(double *lat_array, double *lon_array,
//                       uint16_t num_points, double yaw_angle, double length_ck, double length_x)
//{
//    // 0. 参数检查
//    if (num_points < 2) return;
//
//    // 1. 定义起点和方向点
//    const double start_lat = lat_array[0];
//    const double start_lon = lon_array[0];
//
//    // 2. 计算方向线上的另一点（距离起点1米）
//    double dir_lat, dir_lon;
//    calculate_point_by_azimuth(start_lat, start_lon, 1.0, yaw_angle, &dir_lat, &dir_lon);
//
//    // 3. 计算各点到方向线的垂足
//    for (int i = 1; i < num_points; i++) {
//        // 3.1 计算当前点到方向线的垂足
//        double foot_lat, foot_lon;
//        calculate_foot_point_gps(
//            lat_array[i], lon_array[i],
//            start_lat, start_lon,
//            dir_lat, dir_lon,
//            &foot_lat, &foot_lon
//        );
//
//        // 3.2 更新点为垂足坐标
//        lat_array[i] = foot_lat;
//        lon_array[i] = foot_lon;
//    }
//
//    // 4. 可视化方向线（可选）
//    draw_direction_line(yaw_angle);
//}
void auto_adjust_Task2(double *lat_array, double *lon_array,
                       uint16_t num_points, double yaw_angle, double length_ck, double length_x)
{
    double dis_each;//每个点与起点距离;
    double angle_ck = 0;
    draw_direction_line(yaw_angle);
    double distance_back = (get_two_points_distance(lat_array[(num_points+1) / 2+1], lon_array[(num_points+1) / 2+1], lat_array[(num_points+1) / 2], lon_array[(num_points+1) / 2])
            + get_two_points_distance(lat_array[(num_points+1) / 2], lon_array[(num_points+1) / 2], lat_array[(num_points+1) / 2 - 1], lon_array[(num_points+1) / 2 - 1]) )/2;
    dis_each = get_two_points_distance(lat_array[0], lon_array[0], lat_array[1], lon_array[1]);
    calculate_point_by_azimuth(lat_array[0], lon_array[0],dis_each,yaw_angle,&lat_array[1], &lon_array[1]);
    calculate_point_by_azimuth(lat_array[1], lon_array[1],2*length_x, -1*(90-yaw_angle),&lat_array[num_points - 2], &lon_array[num_points-2]);
//    angle_ck = atan(length_ck / length_x)* RAD_TO_DEG;
    tft180_show_float(0,16*4,angle_ck,2,1);
    for(int i = 1; i < num_points - 1; i+=2)
    {
        if(i == (num_points+1) / 2 || i == ((num_points+1) / 2 - 1))
            continue;
        if( i < (num_points+1) / 2 && i > 1)
        {
            calculate_point_by_azimuth(lat_array[i-2], lon_array[i-2],2*length_ck,yaw_angle,&lat_array[i], &lon_array[i]);
            calculate_point_by_azimuth(lat_array[i], lon_array[i],2*length_x, -1*(90-yaw_angle),&lat_array[num_points - 1-i], &lon_array[num_points-1-i]);
        }
        else if(i > (num_points+1) / 2)
        {
            calculate_point_by_azimuth(lat_array[num_points - 2 - i], lon_array[num_points - 2 - i],length_ck,yaw_angle,&lat_array[i], &lon_array[i]);
            calculate_point_by_azimuth(lat_array[i], lon_array[i],2*length_x, -1*(90-yaw_angle),&lat_array[num_points - 1-i], &lon_array[num_points-1-i]);
        }
    }
    calculate_point_by_azimuth(lat_array[(num_points+1) / 2+1], lon_array[(num_points+1) / 2+1],distance_back, yaw_angle,&lat_array[(num_points+1) / 2], &lon_array[(num_points+1) / 2]);
    calculate_point_by_azimuth(lat_array[(num_points+1) / 2-2], lon_array[(num_points+1) / 2-2],distance_back, yaw_angle,&lat_array[(num_points+1) / 2 - 1], &lon_array[(num_points+1) / 2 - 1]);

}

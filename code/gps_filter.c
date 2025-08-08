// gps_filter.c
#include "gps_filter.h"
#include <math.h>
#include "zf_common_headfile.h"


//// 全局滤波器实例
//static GpsAdvancedFilter gps_filter;
GpsAdvancedFilter gps_filter;

// 初始化滤波器
void gps_filter_init(GpsAdvancedFilter *filter) {
    memset(filter, 0, sizeof(GpsAdvancedFilter));
    filter->index = 0;
    filter->count = 0;
    filter->drift_calibrated = 0;
    filter->last_timestamp = system_getval_ms(); // 使用系统tick初始化
}

// 更新滤波器状态
void gps_filter_update(GpsAdvancedFilter *filter) {
    // 检查是否有新的有效GPS数据```````````````
    if (!gnss_flag || gnss.state != 1 || gnss.satellite_used < 6)
    {
        return;
    }

    // 获取当前时间
    uint32 current_time = system_getval_ms();

    // 计算时间间隔（秒）
    float dt = (filter->last_timestamp > 0) ? (current_time - filter->last_timestamp) / 1000.0f : 0.1f;
    filter->last_timestamp = current_time;

    // 限制最大时间间隔
    if (dt > 1.0f) dt = 0.1f;

    // 1. 更新历史记录
    filter->lat_history[filter->index] = gnss.latitude;
    filter->lon_history[filter->index] = gnss.longitude;

    filter->index = (filter->index + 1) % FILTER_HISTORY_SIZE;
    if (filter->count < FILTER_HISTORY_SIZE) filter->count++;

    // 2. 计算平均值
    double sum_lat = 0, sum_lon = 0;
    for (int i = 0; i < filter->count; i++) {
        sum_lat += filter->lat_history[i];
        sum_lon += filter->lon_history[i];
    }

    double current_lat = sum_lat / filter->count;
    double current_lon = sum_lon / filter->count;

    // 3. 漂移检测和补偿
    const float STATIONARY_SPEED_THRESHOLD = 0.2f; // 0.2 m/s

    // 检测静止状态 (速度 < 0.2 m/s)
    if (gnss.speed < STATIONARY_SPEED_THRESHOLD * 3.6f) { // 注意速度单位转换 km/h -> m/s

        if (filter->reference_time == 0) {
            // 首次进入静止状态
            filter->reference_time = current_time;
            filter->reference_lat = current_lat;
            filter->reference_lon = current_lon;
        } else {
            // 持续静止状态，计算漂移
            uint32 stationary_duration = current_time - filter->reference_time;
            if (stationary_duration > 5000) { // 静止超过5秒
                double elapsed_seconds = stationary_duration / 1000.0;
                filter->drift_rate_lat = (current_lat - filter->reference_lat) / elapsed_seconds;
                filter->drift_rate_lon = (current_lon - filter->reference_lon) / elapsed_seconds;
                filter->drift_calibrated = 1;
            }
        }
    } else {
        // 运动状态，重置参考点
        filter->reference_time = 0;
    }

    // 4. 应用漂移补偿
    if (filter->drift_calibrated) {
        current_lat -= filter->drift_rate_lat * dt;
        current_lon -= filter->drift_rate_lon * dt;
    }

    // 5. 低通滤波输出
    const float ALPHA = 0.3f; // 滤波系数，越小越平滑

    if (filter->filtered_lat == 0 && filter->filtered_lon == 0) {
        // 首次初始化
        filter->filtered_lat = current_lat;
        filter->filtered_lon = current_lon;
    } else {
        filter->filtered_lat = ALPHA * current_lat + (1 - ALPHA) * filter->filtered_lat;
        filter->filtered_lon = ALPHA * current_lon + (1 - ALPHA) * filter->filtered_lon;
    }
}

// 获取滤波后的纬度
double gps_get_filtered_latitude(void) {
    return gps_filter.filtered_lat;
}

// 获取滤波后的经度
double gps_get_filtered_longitude(void) {
    return gps_filter.filtered_lon;
}

// 检测是否静止
uint8 gps_is_stationary(void) {
    const float STATIONARY_SPEED_THRESHOLD = 0.2f; // 0.2 m/s
    return (gnss.speed < STATIONARY_SPEED_THRESHOLD * 3.6f);
}

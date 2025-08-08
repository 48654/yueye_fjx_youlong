// gps_filter.h
#ifndef GPS_FILTER_H
#define GPS_FILTER_H

#include "zf_common_headfile.h"
#include "zf_device_gnss.h"

// 滤波历史记录大小
#define FILTER_HISTORY_SIZE 10

// 高级滤波器结构
typedef struct {
    double lat_history[FILTER_HISTORY_SIZE];
    double lon_history[FILTER_HISTORY_SIZE];
    uint8 index;
    uint8 count;

    // 漂移补偿
    double reference_lat;
    double reference_lon;
    uint32 reference_time;
    double drift_rate_lat; // 纬度漂移率 (度/秒)
    double drift_rate_lon; // 经度漂移率 (度/秒)
    uint8 drift_calibrated;

    // 当前位置
    double filtered_lat;
    double filtered_lon;

    // 最后更新时间
    uint32 last_timestamp;
} GpsAdvancedFilter;

// 函数声明
void gps_filter_init(GpsAdvancedFilter *filter);
void gps_filter_update(GpsAdvancedFilter *filter);
double gps_get_filtered_latitude(void);
double gps_get_filtered_longitude(void);
uint8 gps_is_stationary(void);

extern GpsAdvancedFilter gps_filter;

#endif

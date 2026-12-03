#define  _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <limits.h>
#include <float.h>
#include<math.h>
/*int main() {
    int max_profit = INT_MIN;
    int best_X = 0, best_Y = 0;

    // X和Y以件为单位遍历
    for (int X = 0; X <= 30000; X++) {       // 配件E约束：600X/100 <= 180000 → X <= 30000
        for (int Y = 0; 1.3 * Y<= 30000; Y++) {   // 原料C约束：1.3Y/100 <= 300 
            // 工时约束：80X/100 + 60Y/100 <= 25500
            if (80 * X / 100 + 60 * Y / 100 > 25500) continue;

            // 计算成本和收入
            int revenue = 980 * X + 1100 * Y;
            int material_cost =
                (2.5 * 11000 + 1.2 * 14000 + 700 * 12 + 600 * 17) * X / 100 +
                (3 * 11000 + 1.3 * 18000 + 800 * 12 + 400 * 9) * Y / 100;

            // 计算水费（分段）
            float water = 350 * X / 100 + 200 * Y / 100;
            float water_cost = 0;
            if (water <= 20000) water_cost = water * 2.5;
            else if (water <= 50000) water_cost = 20000 * 2.5 + (water - 20000) * 3.5;
            else water_cost = 20000 * 2.5 + 30000 * 3.5 + (water - 50000) * 5;

            // 计算电费（分段）
            float electricity = 3500 * X / 100 + 4200 * Y / 100;
            float electricity_cost = 0;
            if (electricity <= 100000) electricity_cost = electricity * 0.6;
            else if (electricity <= 300000) electricity_cost = 100000 * 0.6 + (electricity - 100000) * 0.9;
            else electricity_cost = 100000 * 0.6 + 200000 * 0.9 + (electricity - 300000) * 1.5;

            // 总成本与利润
            int total_cost = material_cost + water_cost + electricity_cost + 150 * 3400;
            int profit = revenue - total_cost;

            // 更新最优解
            if (profit > max_profit) {
                max_profit = profit;
                best_X = X;
                best_Y = Y;
            }
        }
    }

    printf("最优产量：产品I=%d件，产品II=%d件，最大利润=%d元\n", best_X, best_Y, max_profit);
    return 0;
}*/
/*int main() {
    int max_profit = INT_MIN;
    int best_X = 0, best_Y = 0;
    int total_cost = 0;
    // X和Y以件为单位遍历
    for (int X = 0; X <= 30000; X++) {       // 配件E约束：600X/100 <= 180000 → X <= 30000
        for (int Y = 0; 1.3 * Y <= 30000; Y++) {   // 原料C约束：1.3Y/100 <= 300 
            // 工时约束：80X/100 + 60Y/100 <= 25500+6000 //加上了加班的时长
            if (80 * X / 100 + 60 * Y / 100 > 31500) continue;

            // 计算成本和收入
            int revenue = 980 * X + 1100 * Y;
            int material_cost =
                (2.5 * 11000 + 1.2 * 14000 + 700 * 12 + 600 * 17) * X / 100 +
                (3 * 11000 + 1.3 * 18000 + 800 * 12 + 400 * 9) * Y / 100;

            // 计算水费（分段）
            float water = 350 * X / 100 + 200 * Y / 100;
            float water_cost = 0;
            if (water <= 20000) water_cost = water * 2.5;
            else if (water <= 50000) water_cost = 20000 * 2.5 + (water - 20000) * 3.5;
            else water_cost = 20000 * 2.5 + 30000 * 3.5 + (water - 50000) * 5;

            // 计算电费（分段）
            float electricity = 3500 * X / 100 + 4200 * Y / 100;
            float electricity_cost = 0;
            if (electricity <= 100000) electricity_cost = electricity * 0.6;
            else if (electricity <= 300000) electricity_cost = 100000 * 0.6 + (electricity - 100000) * 0.9;
            else electricity_cost = 100000 * 0.6 + 200000 * 0.9 + (electricity - 300000) * 1.5;

            // 总成本与利润
            if (80 * X / 100 + 60 * Y / 100 > 25500)
                total_cost = material_cost + water_cost + electricity_cost + 150 * 3400 + (80 * X / 100 + 60 * Y / 100 - 25500) * 40;
            else
                total_cost = material_cost + water_cost + electricity_cost + 150 * 3400 ;
            int profit = revenue - total_cost;

            // 更新最优解
            if (profit > max_profit) {
                max_profit = profit;
                best_X = X;
                best_Y = Y;
            }
        }
    }

    printf("最优产量：产品I=%d件，产品II=%d件，最大利润=%d元\n", best_X, best_Y, max_profit);
    return 0;
}*/

// 常量定义
/*#define PRODUCT1_PRICE 980.0    // 每件产品I收入
#define PRODUCT2_PRICE 1100.0   // 每件产品II收入
#define MATERIAL_COST1 62900.0    // 每百件产品I的原材料成本
#define MATERIAL_COST2 69600.0    // 每百件产品II的原材料成本
#define FIXED_LABOR 510000.0      // 固定人工成本
#define INVENTORY_FIXED 5200.0    // 固定库存费用
#define INVENTORY_X 2196.0        // 库存费用x系数
#define INVENTORY_Y 2226.0        // 库存费用y系数

// 水电费计算函数
double water_cost(int x, int y) {
    double usage = 350 * x / 100 + 200 * y / 100;
    if (usage <= 20000)
        return 2.5 * usage;
    else if (usage <= 50000)
        return 2.5 * 20000 + 3.5 * (usage - 20000);
    else
        return 2.5 * 20000 + 3.5 * 30000 + 5 * (usage - 50000);
}

double electricity_cost(int x, int y) {
    double usage = 3500 * x / 100 + 4200 * y / 100;
    if (usage <= 100000)
        return 0.6 * usage;
    else if (usage <= 300000)
        return 0.6 * 100000 + 0.9 * (usage - 100000);
    else
        return 0.6 * 100000 + 0.9 * 200000 + 1.5 * (usage - 300000);
}

// 计算利润（不允许加班）
double profit_no_overtime(int x, int y) {
    // 约束检查
    if (1.3 * y / 100 > 300) return -DBL_MAX;        // 原料C约束
    if (600 * x / 100 > 180000) return -DBL_MAX;     // 配件E约束
    if (80 * x / 100 + 60 * y / 100 > 25500) return -DBL_MAX;// 工时约束

    // 收入计算
    double revenue = PRODUCT1_PRICE * x + PRODUCT2_PRICE * y;

    // 成本计算
    double cost = MATERIAL_COST1 * x / 100 + MATERIAL_COST2 * y / 100  // 原材料
        + water_cost(x, y) + electricity_cost(x, y) // 水电
        + FIXED_LABOR                             // 人工
        + INVENTORY_FIXED + INVENTORY_X * x / 100 + INVENTORY_Y * y / 100; // 库存

    return revenue - cost;
}

// 计算利润（允许加班）
double profit_with_overtime(int x, int y) {
    // 约束检查
    if (1.3 * y / 100 > 300) return -DBL_MAX;
    if (600 * x / 100 > 180000) return -DBL_MAX;
    int total_hours = 80 * x / 100 + 60 * y / 100;
    if (total_hours > 31500) return -DBL_MAX;  // 总工时上限

    // 加班成本计算
    int overtime = (total_hours > 25500) ? (total_hours - 25500) : 0;
    if (overtime > 6000) return -DBL_MAX;      // 加班时长限制
    double overtime_cost = overtime * 40.0;    // 加班工资

    // 收入计算
    double revenue = PRODUCT1_PRICE * x + PRODUCT2_PRICE * y;

    // 成本计算
    double cost = MATERIAL_COST1 * x / 100 + MATERIAL_COST2 * y / 100
        + water_cost(x, y) + electricity_cost(x, y)
        + FIXED_LABOR + overtime_cost
        + INVENTORY_FIXED + INVENTORY_X * x / 100 + INVENTORY_Y * y / 100;

    return revenue - cost;
}

int main() {
    double max_profit = -DBL_MAX;
    int best_x, best_y;

    // 求解不允许加班情况
    max_profit = -DBL_MAX;
    for (int x = 0; x / 100 <= 300; ++x) {
        for (int y = 0; 1.3 * y / 100 <= 300; ++y) {
            double p = profit_no_overtime(x, y);
            if (p > max_profit) {
                max_profit = p;
                best_x = x;
                best_y = y;
            }
        }
    }

    printf("=== 不允许加班 ===\n");
    printf("最优产量：I=%d件/月, II=%d件/月\n", best_x, best_y);
    printf("最大利润：%.2f元\n", max_profit);
    printf("日均产量：I=%.2f件/天, II=%.2f件/天\n\n",
        best_x / 30.0, best_y / 30.0);

    // 求解允许加班情况
    max_profit = -DBL_MAX;
    for (int x = 0; x / 100 <= 300; ++x) {
        for (int y = 0; 1.3 * y / 100 <= 300; ++y) {  // y约束由循环上限控制
            double p = profit_with_overtime(x, y);
            if (p > max_profit) {
                max_profit = p;
                best_x = x;
                best_y = y;
            }
        }
    }

    printf("=== 允许加班 ===\n");
    printf("最优产量：I=%d件/月, II=%d件/月\n", best_x, best_y);
    printf("最大利润：%.2f元\n", max_profit);
    printf("日均产量：I=%.2f件/天, II=%.2f件/天\n",
        best_x / 30.0, best_y / 30.0);

    return 0;
}*/


// 历史数据结构体（单位保持百件、万小时）
typedef struct {
    double x;    // 产品I产量（百件）
    double y;    // 产品II产量（百件）
    double z;    // 工时数（万小时）
} DataPoint;

// 多项式系数结构体
typedef struct {
    double beta[6]; // 系数项顺序：β0,β1,β2,β3(x?),β4(xy),β5(y?)
} PolynomialCoeff;

// 常量定义
#define PRODUCT_I_PRICE 98000.0    // 每百件产品I的收入
#define PRODUCT_II_PRICE 110000.0
#define NORMAL_HOURS 25.5          // 正常工时上限（万小时→25500小时）
#define MAX_C 300.0               // 原料C最大供应量（吨）
#define MAX_E 180000              // 配件E最大数量（个）
#define DAYS_IN_MONTH 30

// 库存费用参数
#define ORDER_A 1000
#define STORE_A 12.0    // 元/吨/天
#define ORDER_B 1000
#define STORE_B 11.0
#define ORDER_C 1000
#define STORE_C 14.0
#define ORDER_E 1100
#define STORE_E 5.0     // 元/百个/天
#define ORDER_F 1100
#define STORE_F 5.0

// 全局变量：历史数据（根据表3填充完整）
DataPoint dataset[] = {
    // 序号1-8
    {120, 100, 1.20}, {130, 120, 1.29}, {110, 90, 1.12}, {150, 130, 1.40},
    {90, 180, 1.31}, {80, 200, 1.36}, {160, 110, 1.41}, {115, 145, 1.29},
    // 序号9-16
    {85, 95, 1.01}, {145, 160, 1.42}, {150, 85, 1.33}, {170, 115, 1.46},
    {75, 195, 1.34}, {190, 80, 1.54}, {205, 210, 1.62}, {230, 95, 1.75}
};

// 多项式拟合函数
PolynomialCoeff fit_polynomial() {
    PolynomialCoeff coeff = {
        .beta = {0.03164, 0.007855, 0.005638, 8.924e-8, -2.917e-5, 1.036e-6}
    };
    return coeff;
}

// 计算工时预测值
double predict_hours(PolynomialCoeff coeff, double x, double y) {
    return coeff.beta[0] +
        coeff.beta[1] * x +
        coeff.beta[2] * y +
        coeff.beta[3] * x * x +
        coeff.beta[4] * x * y +
        coeff.beta[5] * y * y; 
}

// 计算基础成本
double base_cost(double x, double y) {
    double material_cost =
        2.5 * x * 11000 + 1.2 * x * 14000 + 700 * x * 12 + 600 * x * 17 +
        3 * y * 11000 + 1.3 * y * 18000 + 800 * y * 12 + 400 * y * 9;

    // 水电费阶梯计算
    double water_usage = 350 * x + 200 * y;
    double water_cost = 0;
    if (water_usage <= 20000) {
        water_cost = water_usage * 2.5;
    }
    else if (water_usage <= 50000) {
        water_cost = 20000 * 2.5 + (water_usage - 20000) * 3.5;
    }
    else {
        water_cost = 20000 * 2.5 + 30000 * 3.5 + (water_usage - 50000) * 5;
    }

    double elect_usage = 3500 * x + 4200 * y;
    double elect_cost = 0;
    if (elect_usage <= 100000) {
        elect_cost = elect_usage * 0.6;
    }
    else if (elect_usage <= 300000) {
        elect_cost = 100000 * 0.6 + (elect_usage - 100000) * 0.9;
    }
    else {
        elect_cost = 100000 * 0.6 + 200000 * 0.9 + (elect_usage - 300000) * 1.5;
    }

    double labor_cost = 150 * 3400;
    return material_cost + water_cost + elect_cost + labor_cost;
}

// 库存费用计算
double inventory_cost(double x, double y) {
    double daily_x = x / DAYS_IN_MONTH;
    double daily_y = y / DAYS_IN_MONTH;

    double cost = 0;
    cost += ORDER_A + (2.5 * daily_x + 3 * daily_y) * STORE_A * DAYS_IN_MONTH;
    cost += ORDER_B + 1.2 * daily_x * STORE_B * DAYS_IN_MONTH;
    if (y > 0) cost += ORDER_C + 1.3 * daily_y * STORE_C * DAYS_IN_MONTH;
    cost += ORDER_E + (600 * daily_x / 100) * STORE_E * DAYS_IN_MONTH;
    cost += ORDER_F + (400 * daily_y / 100) * STORE_F * DAYS_IN_MONTH;
    return cost;
}

// 优化求解函数
void optimize(PolynomialCoeff coeff, int include_inventory) {
    double max_profit = -DBL_MAX;
    double best_x = 0, best_y = 0;
    double step = 0.01;

    for (double x = 0; x <= 300; x += step) {
        for (double y = 0; y < 230.77; y += step) {
            if (1.3 * y > MAX_C) continue;
            if (600 * x > MAX_E) continue;

            double hours = predict_hours(coeff, x, y);
            if (hours > NORMAL_HOURS) continue;

            double revenue = x * PRODUCT_I_PRICE + y * PRODUCT_II_PRICE;
            double cost = base_cost(x, y);
            if (include_inventory) cost += inventory_cost(x, y);
            double profit = revenue - cost;

            if (profit > max_profit) {
                max_profit = profit;
                best_x = x;
                best_y = y;
            }
        }
    }

    printf("最优月产量：I=%.2f百件, II=%.2f百件\n", best_x, best_y);
    printf("每日平均：I=%.2f件/天, II=%.2f件/天\n",
        best_x * 100 / DAYS_IN_MONTH, best_y * 100 / DAYS_IN_MONTH);
    printf("最大利润：%.2f万元\n\n", max_profit / 10000);
}

int main() {
    PolynomialCoeff coeff = fit_polynomial();

    printf("===== 问题4(1)：不考虑库存费 =====\n");
    optimize(coeff, 0);

    printf("===== 问题4(2)：考虑库存费 =====\n");
    optimize(coeff, 1);

    return 0;
}
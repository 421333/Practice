#include <iostream>
#include <vector>
#include <string>

// 代表一辆车
class Vehicle {
public:
    Vehicle(const std::string& id) : vehicle_id_(id), speed_(0) {}

    void update_speed(int speed) {
        speed_ = speed;
    }

    void print_status() const {
        std::cout << "Vehicle ID: " << vehicle_id_ 
                  << ", Current Speed: " << speed_ << " km/h" << std::endl;
    }

private:
    std::string vehicle_id_;
    int speed_;
};

// 追踪系统，管理多辆车
class TrackerSystem {
public:
    TrackerSystem() = default;

    // 向系统注册一辆新车
    void register_vehicle(Vehicle* v) {
        registered_vehicles_.push_back(v);
    }

    // 更新系统中特定车辆的速度
    // 注意：这里的 index 是从 1 开始计算的
    void update_vehicle_speed(int index, int speed) {
        Vehicle* v_to_update = registered_vehicles_[index - 1];
        v_to_update->update_speed(speed);
        std::cout << "Updating vehicle at index " << index << std::endl;
    }

    void print_all_statuses() const {
        std::cout << "--- Tracker System Report ---" << std::endl;
        for (const auto& v : registered_vehicles_) {
            v->print_status();
        }
        std::cout << "-----------------------------" << std::endl;
    }

private:
    std::vector<Vehicle*> registered_vehicles_;
};


void setup_fleet(TrackerSystem* system) {
    // 创建几辆车并注册到系统中
    // @attention 问题2 局部变量
    Vehicle car("CAR-001");
    Vehicle truck("TRUCK-002");
    // 传递了局部变量的指针，作用域结束局部变量就被销毁
    system->register_vehicle(&car);
    system->register_vehicle(&truck);
    // system->register_vehicle(new Vehicle("CAR-001"));
    // system->register_vehicle(new Vehicle("TRUCK-002"));
}

int main() {
    TrackerSystem tracker;
    
    setup_fleet(&tracker);

    // 初始状态报告
    tracker.print_all_statuses();

    // 模拟一些更新
    tracker.update_vehicle_speed(1, 80);
    tracker.update_vehicle_speed(2, 65);
    // @attention 问题1 内存溢出
    tracker.update_vehicle_speed(3, 120); // 尝试更新第三辆车

    // 最终状态报告
    tracker.print_all_statuses();

    return 0;
}

#include "config.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <yaml-cpp/node/node.h>

namespace sylar
{
    // 配置变量基类的析构函数实现
    ConfigVarBase::~ConfigVarBase() {}

    // 静态成员变量定义：存储所有配置项的全局map容器
    // key: 配置项名称（如"system.port"）
    // value: ConfigVarBase智能指针（实际指向ConfigVar<T>对象）
    // Config::ConfigVarMap Config::s_datas;

    /**
     * @brief 根据配置项名称查找配置变量（基类指针版本）
     * @param name 配置项名称
     * @return 返回ConfigVarBase智能指针，未找到返回nullptr
     */
    ConfigVarBase::ptr Config::LookupBase(const std::string& name){
        auto it = GetDatas().find(name);
        return it == GetDatas().end() ? nullptr : it->second;
    }


    /**
     * @brief 递归遍历YAML节点，将嵌套结构扁平化为"键-节点"对
     * @param prefix 当前节点的前缀路径（如"system"）
     * @param node 当前YAML节点
     * @param output 输出列表，存储<键名, YAML节点>的pair
     * 
     * 功能说明：
     * 将YAML的层级结构转换为点分隔的扁平键名
     * 例如：system: { port: 9900 } => "system.port": 9900
     */
    void Config::ListAllMember(const std::string& prefix, const YAML::Node& node, std::list<std::pair<std::string, const YAML::Node>>& output){
       // 1. 验证配置名称是否合法（只允许小写字母、数字、点和下划线）
       if(prefix.find_first_not_of("abcdefghijklmnopqrstuvwxyz._0123456789") != std::string::npos){
        SYLAR_LOG_ERROR(SYLAR_ROOT_LOG()) << "Config invalid name: " << prefix << " : " << node;
        return;
       }
       
       // 2. 将当前节点加入输出列表（包括Map类型的父节点）
       output.push_back(std::make_pair(prefix, node));
       
       // 3. 如果当前节点是Map类型，递归处理其子节点
       if(node.IsMap()){
        for(auto it = node.begin(); it != node.end(); ++it){
            // 处理前缀拼接：
            // - 如果prefix为空（根节点），直接使用子键名
            // - 否则用点连接：prefix + "." + 子键名
            // 例如：prefix="" + "system" => "system"
            //       prefix="system" + "port" => "system.port"
            ListAllMember(prefix.empty() ? it->first.as<std::string>() : prefix + "." + it->first.as<std::string>(), it->second, output);
        }
       }
       
    //  【注释掉的代码】处理序列类型（数组），支持：system.ports[0], system.ports[1]
    //    else if(node.IsSequence()){
    //     for(size_t i = 0; i < node.size(); ++i){
    //         ListAllMember(prefix + "[" + std::to_string(i) + "]", node[i], output);
    //     }
    //    }
    
    //  【注释掉的代码】处理标量类型（叶子节点），实际上第25行已经处理了所有类型
    //    else if(node.IsScalar()){
    //         output.push_back(std::make_pair(prefix, node));
    //    }
    }


    /**
     * @brief 从YAML节点加载配置并更新已注册的配置项
     * @param root YAML根节点
     * 
     * 工作流程：
     * 1. 遍历YAML树，提取所有键值对
     * 2. 将键名统一转为小写
     * 3. 查找已注册的配置项
     * 4. 将YAML值转换后更新配置项
     * 
     * 例如：
     * YAML: system: { port: 9900 }
     * 查找已注册的 "system.port" 配置项
     * 将字符串 "9900" 转换为对应类型（int）并更新
     */
    void Config::LoadFromYaml(const YAML::Node& root){
        // 1. 存储扁平化后的所有YAML节点
        std::list<std::pair<std::string, const YAML::Node>> all_nodes;
        
        // 2. 递归遍历YAML树，将嵌套结构扁平化
        //    例如：system.port, system.value, logs[0].name 等
        ListAllMember("", root, all_nodes);

        // 3. 遍历所有扁平化的节点
        for(auto& it : all_nodes){
            std::string key = it.first;
            
            // 跳过空键（根节点的键为空）
            if(key.empty()) continue;
            
            // 4. 将键名转换为小写（配置名称不区分大小写）
            std::transform(key.begin(), key.end(), key.begin(), ::tolower);
            
            // 5. 在已注册的配置项中查找该键名
            ConfigVarBase::ptr var = Config::LookupBase(key);
            
            // 6. 如果找到对应的配置项，则更新其值
            if(var){
                // 情况1：标量值（字符串、数字等简单类型）
                if(it.second.IsScalar()){
                    // 直接获取标量值的字符串表示并转换
                    var->fromString(it.second.Scalar());
                }
                // 情况2：复杂类型（Map、Sequence等）
                else{
                    // 将节点序列化为字符串（YAML格式）后再转换
                    std::stringstream ss;
                    ss << it.second;
                    var->fromString(ss.str());
                }
            }
            // 注意：如果YAML中有配置项但未在代码中注册，会被忽略
        }
    }
}
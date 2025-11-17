#include "../src/config.h"
#include "../src/log.h"
#include <iostream>
#include <list>
#include <string>
#include <vector>
#include <yaml-cpp/node/parse.h>
#include <yaml-cpp/yaml.h>

sylar::ConfigVar<int>::ptr g_int_value_config = sylar::Config::Lookup("system.port", (int)8080, "system port");
// sylar::ConfigVar<int>::ptr g_error_test_1 = sylar::Config::Lookup("system.port", (int)6000, "system port");
// sylar::ConfigVar<float>::ptr g_error_test_2 = sylar::Config::Lookup("system.port", (float)6000.0f, "system port");
sylar::ConfigVar<float>::ptr g_float_value_config = sylar::Config::Lookup("system.value", (float)10.2f, "system value");
sylar::ConfigVar<std::vector<int>>::ptr g_int_vec_value_config = sylar::Config::Lookup("system.int_vec", std::vector<int>{1,2}, "system int vec");
sylar::ConfigVar<std::list<int>>::ptr g_int_list_value_config = sylar::Config::Lookup("system.int_list", std::list<int>{3,4}, "system int list");
sylar::ConfigVar<std::set<int>>::ptr g_int_set_value_config = sylar::Config::Lookup("system.int_set", std::set<int>{5,6}, "system int set");
sylar::ConfigVar<std::unordered_set<int>>::ptr g_int_unordered_set_value_config = sylar::Config::Lookup("system.int_unordered_set", std::unordered_set<int>{5,6}, "system int unordered_set");
sylar::ConfigVar<std::map<std::string, int>>::ptr g_string_int_map_value_config = sylar::Config::Lookup("system.string_int_map", std::map<std::string, int>{{"key1", 1}, {"key2", 2}}, "system string int map");
sylar::ConfigVar<std::unordered_map<std::string, int>>::ptr g_string_int_unordered_map_value_config = sylar::Config::Lookup("system.string_int_unordered_map", std::unordered_map<std::string, int>{{"key1", 1}, {"key2", 2}}, "system string int unordered_map");


void print_yaml(const YAML::Node& node, int level){
    if(node.IsMap()){
        for(auto it = node.begin(); it != node.end(); ++it){
            SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << std::string(level * 4, ' ') << it->first.as<std::string>() << " - " << it->second.Type() << " - " << level;
            print_yaml(it->second, level + 1);
        }
    }
    else if(node.IsSequence()){
        for(size_t i = 0; i < node.size(); ++i){
            SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << std::string(level * 4, ' ') << "[" << i << "] - " << node[i].Type() << " - " << level;
            print_yaml(node[i], level + 1);
        }
    }
    else if(node.IsScalar()){
        SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << std::string(level * 4, ' ') << node.Scalar() << " - " << node.Type() << " - " << level;
    }else if (node.IsNull()) {
        SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << std::string(level * 4, ' ') << "NULL - " << node.Type() << " - " << level;
    }
}

void test_yaml(){
    YAML::Node config = YAML::LoadFile("/home/wcong/code/cpp_code/practice/sylar/bin/config.yaml");
    print_yaml(config, 0);
}

void test_config(){
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << "before: " << g_int_value_config->getValue();
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << "before: " << g_float_value_config->toString();

#define XX(g_var, name, prefix)                                                 \
{                                                                               \
    auto& v = g_var->getValue();                                                \
    for(auto& i : v){                                                           \
        SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << #prefix " "  #name  ": " << i;      \
    }                                                                           \
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << #prefix " "  #name  " yaml: " << g_var->toString();      \
} 


#define XX_MAP(g_var, name, prefix)                                                 \
{                                                                               \
    auto& v = g_var->getValue();                                                \
    for(auto& i : v){                                                           \
        SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << #prefix " "  #name  ": " << i.first << " - " << i.second;      \
    }                                                                           \
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << #prefix " "  #name  " yaml: " << g_var->toString();      \
} 

    XX(g_int_vec_value_config, int_vec, before);
    XX(g_int_list_value_config, int_list, before);
    XX(g_int_set_value_config, int_set, before);
    XX(g_int_unordered_set_value_config, int_unordered_set, before);
    XX_MAP(g_string_int_map_value_config, string_int_map, before);
    XX_MAP(g_string_int_unordered_map_value_config, string_int_unordered_map, before);

    YAML::Node root = YAML::LoadFile("/home/wcong/code/cpp_code/practice/sylar/bin/config.yaml");
    sylar::Config::LoadFromYaml(root);

    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << "after: " << g_int_value_config->getValue();
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << "after: " << g_float_value_config->toString();

    XX(g_int_vec_value_config, int_vec, after);
    XX(g_int_list_value_config, int_list, after);
    XX(g_int_set_value_config, int_set, after);
    XX(g_int_unordered_set_value_config, int_unordered_set, after);
    XX_MAP(g_string_int_map_value_config, string_int_map, after);
    XX_MAP(g_string_int_unordered_map_value_config, string_int_unordered_map, after);
#undef XX
#undef XX_MAP
}



class Person{
public:
    Person(){}
    std::string m_name = "default";
    int m_age = 18;
    bool m_sex = true;

    std::string toString() const {
        std::stringstream ss;
        ss << "[Person name: " << m_name << ", age: " << m_age << ", sex: " << m_sex << "]";
        return ss.str();
    }

    bool operator==(const Person& other) const {
        return m_name == other.m_name && m_age == other.m_age && m_sex == other.m_sex;
    }
};

namespace  sylar{
    // 模板偏特化
    template<>
    class LexicalCast<std::string, Person>{
    public: 
        Person operator()(const std::string& v){
            YAML::Node node = YAML::Load(v);
            Person person;
            person.m_name = node["name"].as<std::string>();
            person.m_age = node["age"].as<int>();
            person.m_sex = node["sex"].as<bool>();
            return person;
        }
    };

    template<>
    class LexicalCast<Person,std::string>{
    public: 
        std::string operator()(const Person& v){
            YAML::Node node;
            node["name"] = v.m_name;
            node["age"] = v.m_age;
            node["sex"] = v.m_sex;
            std::stringstream ss;
            ss << node;
            return ss.str();
        }
    };
}


sylar::ConfigVar<Person>::ptr g_person= sylar::Config::Lookup("class.person", Person(), "system person");
sylar::ConfigVar<std::map<std::string, Person>>::ptr g_map_person = sylar::Config::Lookup("class.map", std::map<std::string, Person>(), "system map person");
sylar::ConfigVar<std::map<std::string, std::vector<Person>>>::ptr g_vec_map_person = sylar::Config::Lookup("class.vec_map", std::map<std::string, std::vector<Person>>(), "system vector person");

void test_class(){
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) <<"before: " << g_person->getValue().toString() << " - " << g_person->toString();
#define XX_PM(g_var, prefix)                                                    \
{                                                                               \
    auto& v = g_var->getValue();                                                \
    for(auto& i : v){                                                           \
        SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << #prefix ": " << i.first << " - " << i.second.toString();      \
    }                                                                           \
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << #prefix " size=" << v.size();      \
} 

    g_person->addListener(1, [](const Person& old_val, const Person& new_val){
        SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << "old_value=" << old_val.toString() <<"new_value=" << new_val.toString();
    });

    XX_PM(g_map_person, "class.map person before");
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << "class.vec_map person before: " << g_vec_map_person->toString();

    YAML::Node root = YAML::LoadFile("/home/wcong/code/cpp_code/practice/sylar/bin/config.yaml");
    sylar::Config::LoadFromYaml(root);
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) <<"after: " << g_person->getValue().toString() << " - " << g_person->toString();

    XX_PM(g_map_person, "class.map person after");
    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << "class.vec_map person after: " << g_vec_map_person->toString();
    
#undef XX_PM
}



void test_log(){
    static sylar::Logger::ptr system_logger = SYLAR_LOG_NAME("system");

    SYLAR_LOG_INFO(system_logger) << "hello system logger";

    std::cout << sylar::LoggerMgr::getInstance()->toYamlString() << std::endl;
    YAML::Node config = YAML::LoadFile("/home/wcong/code/cpp_code/practice/sylar/bin/config.yaml");
    sylar::Config::LoadFromYaml(config);
    std::cout << "========================after load yaml================" << std::endl;
    std::cout << sylar::LoggerMgr::getInstance()->toYamlString() << std::endl;

    SYLAR_LOG_INFO(system_logger) << "hello system logger";


}

int main(){

    // test_yaml();

    // test_config();

    // test_class();

    test_log();
    return 0;
}



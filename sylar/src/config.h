/**
 * @file config.h
 * @brief 配置模块 - 支持从YAML文件加载和管理配置项
 * @details 提供类型安全的配置管理，支持多种数据类型，使用单例模式统一管理
 */

#ifndef __SYLAR_CONFIG_H__
#define __SYLAR_CONFIG_H__

#include <algorithm>
#include <cstddef>
#include <list>
#include <memory>
#include <set>
#include <sstream>
#include <boost/lexical_cast.hpp>  // 用于类型转换
#include <string>
#include "log.h"
#include <map>
#include <vector>
#include <unordered_set>
#include <yaml-cpp/node/node.h>
#include <yaml-cpp/yaml.h>
#include <functional>


namespace sylar
{
    /**
     * @brief 配置变量基类（抽象类）
     * @details 提供配置项的通用接口，定义了序列化和反序列化的虚函数
     *          所有具体的配置类型都需要继承此类
     */
     
    class ConfigVarBase
    {
    public:
        using ptr = std::shared_ptr<ConfigVarBase>;

        /**
         * @brief 构造函数
         * @param name 配置项名称（会自动转为小写）
         * @param description 配置项描述
         */
        ConfigVarBase(const std::string &name, const std::string &description)
            : m_name(name), m_description(description)
        {
            // 将名称统一转为小写，实现大小写不敏感
            std::transform(m_name.begin(), m_name.end(), m_name.begin(), ::tolower);
        }
        
        virtual ~ConfigVarBase();
        
        // 获取配置项名称
        const std::string &getName() const { return m_name; }
        
        // 获取配置项描述
        const std::string &getDescription() const { return m_description; }

        

        /**
         * @brief 将配置值序列化为字符串
         * @return 字符串形式的配置值
         */
        virtual std::string toString() = 0;
        
        /**
         * @brief 从字符串反序列化配置值
         * @param val 字符串形式的值
         * @return 成功返回true，失败返回false
         */
        virtual bool fromString(const std::string &val) = 0;

        virtual std::string getTypeName() const = 0;

    private:
        std::string m_name;         // 配置项名称
        std::string m_description;  // 配置项描述
    };

    // #region 偏特化
      // F from_type, T to_type
      template<class F, class T>
      class LexicalCast{
      public:
          T operator()(const F& v){
              return boost::lexical_cast<T>(v);
          }
      };
  
      // 模板偏特化vector
      template<class T>
      class LexicalCast<std::string, std::vector<T>>{
      public: 
          std::vector<T> operator()(const std::string& v){
              YAML::Node node = YAML::Load(v);
              std::vector<T> vec;
              std::stringstream ss;
              for(size_t i = 0; i < node.size(); ++i){
                  ss.str("");
                  ss<<node[i];
                  vec.push_back(LexicalCast<std::string, T>()(ss.str()));    
              }
              return vec;
          }
      };
  
      template<class T>
      class LexicalCast<std::vector<T>,std::string>{
      public: 
          std::string operator()(const std::vector<T>& v){
              YAML::Node node;
              for(auto& i :v){
                  node.push_back(YAML::Load(LexicalCast<T, std::string>()(i)));
              }
              std::stringstream ss;
              ss << node;
              return ss.str();
          }
      };
  
      // 模板偏特化list
      template<class T>
      class LexicalCast<std::string, std::list<T>>{
      public: 
          std::list<T> operator()(const std::string& v){
              YAML::Node node = YAML::Load(v);
              std::list<T> vec;
              std::stringstream ss;
              for(size_t i = 0; i < node.size(); ++i){
                  ss.str("");
                  ss<<node[i];
                  vec.push_back(LexicalCast<std::string, T>()(ss.str()));    
              }
              return vec;
          }
      };
  
      template<class T>
      class LexicalCast<std::list<T>,std::string>{
      public: 
          std::string operator()(const std::list<T>& v){
              YAML::Node node;
              for(auto& i :v){
                  node.push_back(YAML::Load(LexicalCast<T, std::string>()(i)));
              }
              std::stringstream ss;
              ss << node;
              return ss.str();
          }
      };
  
  
      // 模板偏特化set
      template<class T>
      class LexicalCast<std::string, std::set<T>>{
      public: 
          std::set<T> operator()(const std::string& v){
              YAML::Node node = YAML::Load(v);
              std::set<T> vec;
              std::stringstream ss;
              for(size_t i = 0; i < node.size(); ++i){
                  ss.str("");
                  ss<<node[i];
                  vec.insert(LexicalCast<std::string, T>()(ss.str()));    
              }
              return vec;
          }
      };
  
      template<class T>
      class LexicalCast<std::set<T>,std::string>{
      public: 
          std::string operator()(const std::set<T>& v){
              YAML::Node node;
              for(auto& i :v){
                  node.push_back(YAML::Load(LexicalCast<T, std::string>()(i)));
              }
              std::stringstream ss;
              ss << node;
              return ss.str();
          }
      };
  
      // 模板偏特化unordered_set
      template<class T>
      class LexicalCast<std::string, std::unordered_set<T>>{
      public: 
          std::unordered_set<T> operator()(const std::string& v){
              YAML::Node node = YAML::Load(v);
              std::unordered_set<T> vec;
              std::stringstream ss;
              for(size_t i = 0; i < node.size(); ++i){
                  ss.str("");
                  ss<<node[i];
                  vec.insert(LexicalCast<std::string, T>()(ss.str()));    
              }
              return vec;
          }
      };
  
      template<class T>
      class LexicalCast<std::unordered_set<T>,std::string>{
      public: 
          std::string operator()(const std::unordered_set<T>& v){
              YAML::Node node;
              for(auto& i :v){
                  node.push_back(YAML::Load(LexicalCast<T, std::string>()(i)));
              }
              std::stringstream ss;
              ss << node;
              return ss.str();
          }
      };
  
      // 模板偏特化map
      template<class T>
      class LexicalCast<std::string, std::map<std::string, T>>{
      public: 
          std::map<std::string, T> operator()(const std::string& v){
              YAML::Node node = YAML::Load(v);
              std::map<std::string, T> vec;
              std::stringstream ss;
              for(auto it = node.begin(); it != node.end(); ++it){
                  ss.str("");
                  ss<<it->second;
                  vec.insert(std::make_pair(it->first.as<std::string>(), LexicalCast<std::string, T>()(ss.str())));    
              }
              return vec;
          }
      };
  
      template<class T>
      class LexicalCast<std::map<std::string, T>,std::string>{
      public: 
          std::string operator()(const std::map<std::string, T>& v){
              YAML::Node node;
              for(auto& i :v){
                  node[i.first] = YAML::Load(LexicalCast<T, std::string>()(i.second));
              }
              std::stringstream ss;
              ss << node;
              return ss.str();
          }
      };
  
      // 模板偏特化unordered_map
      template<class T>
      class LexicalCast<std::string, std::unordered_map<std::string, T>>{
      public: 
          std::unordered_map<std::string, T> operator()(const std::string& v){
              YAML::Node node = YAML::Load(v);
              std::unordered_map<std::string, T> vec;
              std::stringstream ss;
              for(auto it = node.begin(); it != node.end(); ++it){
                  ss.str("");
                  ss<<it->second;
                  vec.insert(std::make_pair(it->first.as<std::string>(), LexicalCast<std::string, T>()(ss.str())));    
              }
              return vec;
          }
      };
  
      template<class T>
      class LexicalCast<std::unordered_map<std::string, T>,std::string>{
      public: 
          std::string operator()(const std::unordered_map<std::string, T>& v){
              YAML::Node node;
              for(auto& i :v){
                  node[i.first] = YAML::Load(LexicalCast<T, std::string>()(i.second));
              }
              std::stringstream ss;
              ss << node;
              return ss.str();
          }
      };
    // #endregion

    /**
     * @brief 类型化配置变量模板类
     * @tparam T 配置值的类型（如int、float、string等）
     * @tparam FromStr 自定义仿函数，用来实现自定义类型的FromString()
     * @tparam ToStr 自定义仿函数，用来实现自定义类型ToString()
     * @details 继承自ConfigVarBase，实现了具体类型的配置存储和转换
     *          使用boost::lexical_cast进行类型转换
     */
    template <class T, class FromStr = LexicalCast<std::string, T>, class ToStr = LexicalCast<T, std::string>>
    class ConfigVar : public ConfigVarBase
    {
    public:
        using ptr = std::shared_ptr<ConfigVar>;
        // 回调函数
        using on_change_cb = std::function<void(const T& old_value, const T& new_value)>;

        /**
         * @brief 构造函数
         * @param name 配置项名称
         * @param default_value 默认值
         * @param description 配置描述
         */
        ConfigVar(const std::string &name, const T &default_value, const std::string &description)
            : ConfigVarBase(name, description), m_value(default_value)
        {
        }

        const T getValue() const { return m_value; }
        
        void setValue(const T& val) {
            // m_value = val; 
            if(val == m_value){
                return;
            }
            for(auto& cb :m_cbs){
                cb.second(m_value, val);  //回调
            }
            m_value = val;
        } 


        std::string getTypeName() const override { return typeid(T).name(); }

        void addListener(uint64_t key, on_change_cb cb){
            m_cbs[key] = cb;
        }

        void delListener(uint64_t key){
            m_cbs.erase(key);
        }

        on_change_cb getListener(uint64_t key){
            auto it = m_cbs.find(key);
            return it == m_cbs.end() ? nullptr : it->second;
        }

        void clearListener(){
            m_cbs.clear();
        }


        /**
         * @brief 将配置值转换为字符串
         * @return 字符串形式的配置值，转换失败返回空字符串
         * @details 使用boost::lexical_cast进行类型转换
         */
        std::string toString() override
        {
            try
            {
                // 使用boost库将任意类型转换为string
                // return boost::lexical_cast<std::string>(m_value);
                return ToStr()(m_value);
            }
            catch (const std::exception &e)
            {
                SYLAR_LOG_ERROR(SYLAR_ROOT_LOG()) << "ConfigVar::toString exception " 
                    << e.what() << " convert: " << typeid(m_value).name() << " to string";
            }
            return "";
        }

        /**
         * @brief 从字符串解析并设置配置值
         * @param val 字符串形式的配置值
         * @return 成功返回true，失败返回false
         * @details 使用boost::lexical_cast将字符串转换为目标类型
         */
        virtual bool fromString(const std::string &val) override
        {
            try
            {
                // 使用boost库将string转换为任意类型T
                // m_value = boost::lexical_cast<T>(val);
                setValue(FromStr()(val));
                return true;
            }
            catch (const std::exception &e)
            {
                SYLAR_LOG_ERROR(SYLAR_ROOT_LOG()) << "ConfigVar::fromString exception " 
                    << e.what() << " convert: string to " << typeid(m_value).name();
            }
            return false;
        }




    private:
        T m_value;  // 实际存储的配置值
        // function没有比较的方法，所以需要维护（更新，删除）无法操作，所以借助map的key来进行
        std::map<uint64_t, on_change_cb> m_cbs;
    };


    /**
     * @brief 配置管理器（单例模式）
     * @details 负责配置项的注册、查找和从YAML加载
     *          使用静态map存储所有配置项，提供全局访问
     */
    class Config{
    public:
        // 配置项容器类型：键名 -> 配置项基类指针
        using ConfigVarMap = std::map<std::string, ConfigVarBase::ptr>;
        
        /**
         * @brief 查找或创建配置项（带默认值版本）
         * @tparam T 配置值类型
         * @param name 配置项名称（只允许小写字母、数字、点和下划线）
         * @param default_value 默认值
         * @param description 配置描述
         * @return 配置项的智能指针
         * @throws std::invalid_argument 如果配置名称不合法
         * 
         * @note typename关键字说明：
         *       在模板中，当::后面是类型名时，需要用typename告诉编译器
         *       这里ConfigVar<T>::ptr是一个类型，不是变量
         */
        template<class T>
        static typename ConfigVar<T>::ptr Lookup(const std::string& name, const T& default_value, const std::string& description = ""){
            // 1. 先尝试查找是否已存在该配置项
            auto tmp = Lookup<T>(name);  // 返回 ConfigVar<T>::ptr 
            auto it = GetDatas().find(name);
            if(it != GetDatas().end()){
                auto tmp = std::dynamic_pointer_cast<ConfigVar<T>>(it->second);
                if(tmp){
                    SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << "Lookup name=" << name << " exists";
                    return tmp;
                }else{
                    SYLAR_LOG_ERROR(SYLAR_ROOT_LOG()) << "Lookup name=" << name << " exists, but type mismatch " << typeid(T).name() << " real_type=" << it->second->getTypeName();
                    return nullptr;
                }
            }
        
            
            // 2. 验证配置名称的合法性
            if(name.find_first_not_of("abcdefghijklmnopqrstuvwxyz._0123456789") != std::string::npos){
                SYLAR_LOG_ERROR(SYLAR_ROOT_LOG()) << "Lookup name invalid " << name;
                throw std::invalid_argument(name);
            }
            
            // 3. 创建新的配置项并存入map
            typename ConfigVar<T>::ptr v(new ConfigVar<T>(name, default_value, description));
            GetDatas()[name] = v;
            return v;
        }

        /**
         * @brief 查找已存在的配置项（不创建）
         * @tparam T 配置值类型
         * @param name 配置项名称
         * @return 配置项的智能指针，未找到返回nullptr
         * 
         * @details 使用dynamic_pointer_cast进行类型转换
         *          如果类型不匹配（例如注册的是int，查找的是float），返回nullptr
         */
        template<class T>
        static typename ConfigVar<T>::ptr Lookup(const std::string& name){
            auto it = GetDatas().find(name);
            if(it != GetDatas().end()){
                // 动态转换：将基类指针转为派生类指针
                // 如果实际类型不是ConfigVar<T>，会返回nullptr
                return std::dynamic_pointer_cast<ConfigVar<T>>(it->second);
            }
            return nullptr;
        }

        /**
         * @brief 从YAML节点加载配置
         * @param root YAML根节点
         * @details 遍历YAML树，更新已注册的配置项
         */
        static void LoadFromYaml(const YAML::Node& root);
        
        /**
         * @brief 递归遍历YAML节点，扁平化为键值对列表
         * @param prefix 当前节点的前缀路径
         * @param node YAML节点
         * @param output 输出的键值对列表
         */
        static void ListAllMember(const std::string& prefix, const YAML::Node& node, std::list<std::pair<std::string, const YAML::Node>>& output);

        /**
         * @brief 根据名称查找配置项（返回基类指针）
         * @param name 配置项名称
         * @return 基类指针，未找到返回nullptr
         */
        static ConfigVarBase::ptr LookupBase(const std::string& name);
        
    private:
        // 全局配置项容器（静态成员）
        // static ConfigVarMap s_datas;
        // 为了确保s_datas先被初始化，避免静态成员变量初始化顺序不一致的问题
        static ConfigVarMap& GetDatas(){
            static ConfigVarMap s_datas;
            return s_datas;
        }
    };

}

#endif
#include <iostream>
#include <string>
#include <thread>

using namespace std;

class Animal {
private:
  char *m_name; // 8
  int m_age;    // 4
  // 对齐8的倍数， 16
public:
  Animal(char *name, int age) : m_name(name), m_age(age) {}
  virtual void show() = 0;
  virtual ~Animal(){

  }
};

class Dog : public Animal {
private:
  bool m_male;

public:
  Dog(char *name, int age, bool male) : Animal(name, age), m_male(male) {}
  void show() override { cout << "wang~" << endl; }
};

class Cat : public Animal {
private:
  bool m_male;

public:
  Cat(char *name, int age, bool male) : Animal(name, age), m_male(male) {}
  void show() override { cout << "miao~" << endl; }
};

int main() {

  cout << sizeof(Animal) << endl;
  cout << sizeof(Dog) << endl;

  char *name = (char *)"xiao huang";

  Animal* animal = new Dog((char*)("xiaohuang"), 3, true);

  animal->show();

  thread t1([](Animal *animal) {
    Dog *d = (Dog *)animal;
    d->show();
    delete d;
  }, animal);

  animal = new Cat((char*)("xiaomei"), 3, true);
  animal->show();

  thread t2([](Animal *animal) {
    Cat *c = (Cat *)animal;
    c->show();
    delete c;
  }, animal);

  t1.join();
  t2.join();

  // 有内存泄露
  // 使用shared_ptr 或者手动delete
  

}
#include <emscripten/bind.h>
#include <emscripten/val.h>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <iomanip>
using emscripten::val;
struct Student { int rollNumber; std::string name, grade; double marks; };
static std::vector<Student> students;
static std::string esc(const std::string& x) {
 std::ostringstream o;
 for (unsigned char c:x) switch(c) {
 case '"': o<<"\\\""; break; case '\\': o<<"\\\\"; break;
 case '\n': o<<"\\n"; break; case '\r': o<<"\\r"; break; case '\t': o<<"\\t"; break;
 default: if(c<0x20) o<<"\\u"<<std::hex<<std::setw(4)<<std::setfill('0')<<(int)c; else o<<c;
 } return o.str();
}
static std::string json(const Student& s) {
 std::ostringstream o; o<<"{\"rollNumber\":"<<s.rollNumber<<",\"name\":\""<<esc(s.name)<<"\",\"grade\":\""<<esc(s.grade)<<"\",\"marks\":"<<s.marks<<"}"; return o.str();
}
std::string getStudents() { std::string r="["; for(size_t i=0;i<students.size();++i){if(i)r+=",";r+=json(students[i]);}return r+"]"; }
bool addStudent(int roll,const std::string& name,const std::string& grade,double marks) {
 if(roll<=0||name.empty()||grade.empty()||marks<0||marks>100)return false;
 if(std::any_of(students.begin(),students.end(),[roll](const Student&s){return s.rollNumber==roll;}))return false;
 students.push_back({roll,name,grade,marks});return true;
}
bool updateStudent(int roll,const std::string& name,const std::string& grade,double marks) {
 if(name.empty()||grade.empty()||marks<0||marks>100)return false;
 auto i=std::find_if(students.begin(),students.end(),[roll](const Student&s){return s.rollNumber==roll;});
 if(i==students.end())return false;i->name=name;i->grade=grade;i->marks=marks;return true;
}
bool deleteStudent(int roll) {
 auto i=std::find_if(students.begin(),students.end(),[roll](const Student&s){return s.rollNumber==roll;});
 if(i==students.end())return false;students.erase(i);return true;
}
std::string searchStudent(int roll) {
 auto i=std::find_if(students.begin(),students.end(),[roll](const Student&s){return s.rollNumber==roll;});
 return i==students.end()?"null":json(*i);
}
void loadStudents(const std::string& data) {
 students.clear();try {
 val a=val::global("JSON").call<val>("parse",val(data));unsigned n=a["length"].as<unsigned>();
 for(unsigned i=0;i<n;++i){val x=a[i];Student s{x["rollNumber"].as<int>(),x["name"].as<std::string>(),x["grade"].as<std::string>(),x["marks"].as<double>()};
 if(s.rollNumber>0&&!s.name.empty()&&!s.grade.empty()&&s.marks>=0&&s.marks<=100)students.push_back(s);}
 }catch(...){students.clear();}
}
EMSCRIPTEN_BINDINGS(student_management) {
 emscripten::function("getStudents",&getStudents);
 emscripten::function("addStudent",&addStudent);
 emscripten::function("updateStudent",&updateStudent);
 emscripten::function("deleteStudent",&deleteStudent);
 emscripten::function("searchStudent",&searchStudent);
 emscripten::function("loadStudents",&loadStudents);
}
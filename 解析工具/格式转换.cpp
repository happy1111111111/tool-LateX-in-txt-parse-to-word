#include <iostream>
#include <windows.h>
#include <string>
#include <fstream>
using namespace std;

string status_code_(int status_code){
	if(status_code == 0){
		return "正常";
	}
	return "异常"; 
}

//                         是否转换  原字符串 要被替换的内容 要去替换的内容     
string translate_LaTeX_sign(bool A,string line){//替换LaTeX的标识符 
	if(A == false){
		return line;
	}
	
	size_t pos = 0;
	while((pos = line.find("\\[",pos)) != string::npos){// \[，\]， 
		line.replace(pos,2,"$$");
		pos += 2;
	}
	pos = 0;
	while((pos = line.find("\\]",pos)) != string::npos){// \[，\]， 
		line.replace(pos,2,"$$");
		pos += 2;
	}
	return line;  
}

//             是否转换  原字符串 要被替换的内容 要去替换的内容  
void write_miku(bool A,string name_input){//抄录miku 
	cout<<"开始初始化miku.md"<<endl; 
	ifstream fileA(name_input.c_str());
    ofstream fileB("miku.md");
    if (!fileA.is_open()) {
    	cerr << "无法打开文件 a" << std::endl;
    	return ;
    }
    if (!fileB.is_open()) {
        cerr << "无法打开文件 b" << std::endl;
        return ;
    }
    cout<<"开始刷新miku.md"<<endl; 
    string line;
	while (getline(fileA,line)) { // 从 a 读
		fileB<<translate_LaTeX_sign(A,line)<<endl;       // 写入到 b
	}
	cout << "miku.md刷新完成" << endl;
    fileA.close();
    fileB.close();
}

int main(){
	int status_code;
	cout<<"xiangchenkai@outlook.com 万能格式转换工具箱"<<endl;
	char address[100];
	string address_s;
	GetModuleFileNameA(NULL,address,100);
	address_s = address;
	size_t pos = address_s.find_last_of("\\/");
	address_s = address_s.substr(0,pos);
	
	string cmd_order;
	
	cout<<"发送命令 pandoc -v"<<endl;
	status_code = system("pandoc -v");
	cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
	cout<<endl;
	
	cout<<"请把文件放在 "<<address_s<<" 目录下"<<endl;
	cout<<endl;
	
	int a;
	string name_input;
	string name_output;
	while(1){
		cout<<"[1]Markdown(.txt) 到 docx [2]Markdown(.md) 到 docx [3]docx 互转 pdf [4]任意 到 任意 "<<endl
		<<"[10]打开该路径下的资源管理器 [11]清屏 [12]退出"<<endl;
		cin>>a;
		switch(a){
			case 1://Markdown(.txt) 到 docx
				cout<<"被转换的文件名(不含后缀.txt): ";
				cin>>name_input;
				name_input = name_input + ".txt";
				cout<<"输出文件名(不含后缀.docx,如果同上就按PgUp): ";
				cin>>name_output;
				name_output = name_output + ".docx";
				cout<<"是否存在公式 [1]是(只支持$$和\\[，\\]， ) [2]否"<<endl;
				cin>>a;
				if(a == 2){//没公式 
					write_miku(false,name_input);
					
    				cmd_order = "pandoc miku.md -o " + name_output;
					cout<<"发送命令 "<<cmd_order<<endl;
					status_code = system(cmd_order.c_str());
					cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
					
				}else{//有公式
				    write_miku(true,name_input);
    			    
    				cmd_order = "pandoc miku.md -o " + name_output;
					cout<<"发送命令 "<<cmd_order<<endl;
					status_code = system(cmd_order.c_str());
					cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
				}
				
				break;
				
			case 2://Markdown(.md) 到 docx
				cout<<"被转换的文件名(不含后缀.md): ";
				cin>>name_input;
				name_input = name_input + ".md";
				cout<<"输出文件名(不含后缀.docx,如果同上就按PgUp): ";
				cin>>name_output;
				name_output = name_output + ".docx";
				cout<<"是否存在公式 [1]是(只支持$$和[\\，\\]) [2]否"<<endl;
				cin>>a;
				if(a == 2){//没公式 
    				cmd_order = "pandoc " + name_input + " -o " + name_output;
					cout<<"发送命令 "<<cmd_order<<endl;
					status_code = system(cmd_order.c_str());
					cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
					
				}else{//有公式
				    write_miku(true,name_input);
    				cmd_order = "pandoc miku.md -o " + name_output;
					cout<<"发送命令 "<<cmd_order<<endl;
					status_code = system(cmd_order.c_str());
					cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
				}
				break;
				
			case 3://docx 互转 pdf
				cout<<"[1]pdf -> docx [2]docx -> pdf"<<endl;
				cin>>a;
				if(a == 1){//pdf -> docx
					cout<<"被转换的文件名(不含后缀.pdf): ";
					cin>>name_input;
					name_input = name_input + ".pdf";
					cout<<"输出文件名(不含后缀.docx,如果同上就按PgUp): ";
					cin>>name_output;
					name_output = name_output + ".docx";
					
					cmd_order = "pandoc " + name_input + " -o " + name_output;
					
					cout<<"发送命令 "<<cmd_order<<endl;
					status_code = system(cmd_order.c_str());
					cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
					
				}else if(a == 2){//docx -> pdf
					cout<<"被转换的文件名(不含后缀.docx): ";
					cin>>name_input;
					name_input = name_input + ".docx";
					cout<<"输出文件名(不含后缀.pdf,如果同上就按PgUp): ";
					cin>>name_output;
					name_output = name_output + ".pdf";
					
					cmd_order = "pandoc " + name_input + " -o " + name_output;
					cout<<"发送命令 "<<cmd_order<<endl;
					status_code = system(cmd_order.c_str());
					cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
				}
				break;
			case 4://任意 到 任意
				cout<<"===========查询支持的输入文件=============="<<endl;
				cmd_order = "pandoc --list-input-formats";
				cout<<"发送命令 "<<cmd_order<<endl;
				status_code = system(cmd_order.c_str());
				cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
				cout<<endl<<"被转换的文件名(包含后缀)"<<endl;
				cin>>name_input;

				cout<<"===========查询支持的输入文件=============="<<endl;
				cmd_order = "pandoc --list-output-formats";
				cout<<"发送命令 "<<cmd_order<<endl;
				status_code = system(cmd_order.c_str());
				cout<<endl<<"输出文件名(包含后缀,如果同上就按PgUp): ";
				cin>>name_output;
				
				cmd_order = "pandoc "+ name_input +" -o " + name_output;
				
				cout<<"发送命令 "<<cmd_order<<endl;
				status_code = system(cmd_order.c_str());
				cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
				break;
			case 10://[10]打开该路径下的资源管理器explorer
				cmd_order = "explorer " + address_s;
				cout<<"发送命令 "<<cmd_order<<endl;
				status_code = system(cmd_order.c_str());
				cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
				break;
			case 11://cls
				cmd_order = "cls";
				cout<<"发送命令 "<<cmd_order<<endl;
				status_code = system(cmd_order.c_str());
				cout<<"状态码 "<<status_code<<" "<<status_code_(status_code)<<endl;
				break;
			case 12:
				return 0;
				break;//严谨 
		}
	}
	return 0;//依旧严谨 
}

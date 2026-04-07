#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <fstream>


void printMenu();
void addTask(std::vector<std::string>& tasks);
void viewTasks(std::vector<std::string>& tasks);
void deleteTask(std::vector<std::string>& tasks);
void fileHandling(std::vector<std::string>& tasks, std::string& file_name);
void saveTasktoFile(std::vector<std::string>& tasks, std::string& name);
void loadTasksfromFile(std::vector<std::string>& tasks, std::string& file_name);



int main() {
	std::vector<std::string> tasks;
	int choice = 0;
	std::string file_name = "todoList.txt";

	std::cout << "正在从文件加载待做任务，请稍等" << std::endl;
	loadTasksfromFile(tasks, file_name);

	if (!tasks.empty()) {
		std::cout << "待做任务加载成功" << std::endl;
	}

	std::cout << "=====简易事项待办列表=====" << std::endl;


	do {
		printMenu();
		std::cin >> choice;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "所选项必须为数字，请重试" << std::endl;
			continue;
		}

		// 清除输入缓冲区，防止后续getline读取到换行符
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		switch (choice) {
		case 1:
			addTask(tasks);
			break;
		case 2:
			viewTasks(tasks);
			break;
		case 3:
			deleteTask(tasks);
			break;
		case 4:
			fileHandling(tasks, file_name);
			break;
		case 5:
			std::cout << "欢迎使用简易事项代办列表，下次再见" << std::endl;
			break;
		default:
			std::cout << "无效选择，请重试" << std::endl;
		}
	} while (choice != 5);


	return 0;
}

void printMenu() {
	std::cout << "<----主菜单---->" << std::endl;
	std::cout << "1.添加代做任务" << std::endl;
	std::cout << "2.查看待做任务" << std::endl;
	std::cout << "3.删除待做任务" << std::endl;
	std::cout << "4.进行文件操作" << std::endl;
	std::cout << "5.退出程序    " << std::endl;
	std::cout << "请您输入选项：";
}

void addTask(std::vector<std::string>& tasks) {
	std::string task;
	std::cout << "请输入您要添加的任务：";
	std::getline(std::cin, task);

	if (!task.empty()) {
		tasks.push_back(task);
		std::cout << "任务添加成功" << std::endl;
	}
	else {
		std::cout << "待添加任务不能为空" << std::endl;
	}
}

void viewTasks(std::vector<std::string>& tasks) {
	if (!tasks.empty()) {
		std::cout << "_____待办事项如下_____" << std::endl;
		for (int i = 0; i < tasks.size(); i++) {
			std::cout << i + 1 << "." << tasks[i] << std::endl;
		}
		std::cout << "您还有" << tasks.size() << "个任务需要完成" << std::endl;
	}
	else {
		std::cout << "您目前没有需要完成的任务" << std::endl;
	}
}

void deleteTask(std::vector<std::string>& tasks) {
	if (tasks.empty()) {
		std::cout << "当前没有可删除任务" << std::endl;
		return;
	}

	viewTasks(tasks);
	int choice;
	std::cout << "请选择待删除的任务: ";
	std::cin >> choice;

	if (std::cin.fail()) {
		std::cin.clear(); // 清除错误状态
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "请输入正确的选项" << std::endl;
		return;
	}

	if (choice >= 1 && choice <= tasks.size()) {
		std::string deleted_task = tasks[choice - 1];
		tasks.erase(tasks.begin() + choice - 1);
		std::cout << deleted_task << "删除成功" << std::endl;
	}
	else {
		std::cout << "任务选项不存在，请输入正确选项" << std::endl;
	}

}

void fileHandling(std::vector<std::string>& tasks, std::string& file_name) {
	int choice = 0;

	do {
		std::cout << "<----文件操作选项---->" << std::endl;
		std::cout << "1.保存任务到文件" << std::endl;
		std::cout << "2.从文件加载任务" << std::endl;
		std::cout << "3.查看文件内容" << std::endl;
		std::cout << "4.返回到主程序    " << std::endl;
		std::cout << "请您输入选项：";
		std::cin >> choice;

		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "所选项必须为数字，请重试" << std::endl;
			return;
		}

		switch (choice) {
		case 1:
			saveTasktoFile(tasks, file_name);
			break;
		case 2:
			loadTasksfromFile(tasks, file_name);
			break;
		case 3:
		{
			std::cout << "<-----文件包含内容如下----->" << std::endl;
			std::ifstream inFile(file_name);

			if (!inFile.is_open()) {
				std::cout << "文件打开失败，请重试" << std::endl;
				continue;
			}

			std::string task;
			int count = 1;
			while (std::getline(inFile, task)) {
				std::cout << count << "." << task << std::endl;
			}
			inFile.close();
			std::cout << "当前共有" << count << "个任务待处理" << std::endl;

		}break;
		case 4:
			std::cout << "返回主菜单..." << std::endl;
			break;
		default:
			std::cout << "无效选择，请重试" << std::endl;
		}
	} while (choice != 4);

	return;
}

void saveTasktoFile(std::vector<std::string>& tasks, std::string& file_name) {
	std::ofstream outFile(file_name);

	// 判断文件是否打开成功
	if (!outFile.is_open()) {
		std::cout << "文件打开失败" << std::endl;
		return;
	}

	for (int i = 0; i < tasks.size(); i++) {
		outFile << tasks[i] << std::endl;
	}
	outFile.close();
	std::cout << "任务写入文件成功" << std::endl;
}

void loadTasksfromFile(std::vector<std::string>& tasks, std::string& file_name) {
	tasks.clear();
	std::ifstream inFile(file_name);

	if (!inFile.is_open()) {
		std::cout << "文件打开失败，请检查文件是否存在" << std::endl;
		return;
	}

	std::string task;
	while (std::getline(inFile, task)) {
		tasks.push_back(task);
	}

	inFile.close();
	std::cout << "任务加载完成" << "共加载" << tasks.size() << "个任务" << std::endl;
}
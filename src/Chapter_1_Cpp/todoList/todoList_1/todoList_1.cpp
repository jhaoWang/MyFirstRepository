#include <iostream>
#include <vector>
#include <string>
#include <limits>


void printMenu();
void addTask(std::vector<std::string>& tasks);
void viewTasks(std::vector<std::string>& tasks);
void deleteTask(std::vector<std::string>& tasks);



int main() {
	std::vector<std::string> tasks;
	int choice = 0;
	std::cout << "=====简易事项待办列表=====" << std::endl;

	do {
		printMenu();
		std::cin >> choice;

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
			std::cout << "欢迎使用简易事项代办列表，下次再见" << std::endl;
			break;
		default:
			std::cout << "无效选择，请重试" << std::endl;
		}
	} while (choice != 4);


	return 0;
}

void printMenu() {
	std::cout << "<----主菜单---->" << std::endl;
	std::cout << "1.添加代做任务" << std::endl;
	std::cout << "2.查看待做任务" << std::endl;
	std::cout << "3.删除待做任务" << std::endl;
	std::cout << "4.退出程序    " << std::endl;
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
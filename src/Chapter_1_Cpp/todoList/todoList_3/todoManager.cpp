#include "todoManager.h"
#include <iostream>
#include <limits>
#include <fstream>

todoManager::todoManager() :TodoList(std::make_unique<todoList>()) {}

void todoManager::run() {
	std::cout << "<-----待办事项面向对象版----->" << std::endl;
	std::cout << "当前文件" << TodoList->getFilename() << std::endl;

	handleMainmenu();
}

void todoManager::printMainmenu()const {
	std::cout << "<----主菜单---->" << std::endl;
	std::cout << "1.添加代做任务" << std::endl;
	std::cout << "2.查看待做任务" << std::endl;
	std::cout << "3.删除待做任务" << std::endl;
	std::cout << "4.进行文件操作" << std::endl;
	std::cout << "5.任务信息统计" << std::endl;
	std::cout << "6.清除所有任务" << std::endl;
	std::cout << "7.退出程序" << std::endl;
	std::cout << "请您输入1-7中的选项：";
}

void todoManager::printFilemenu()const {
	std::cout << "<-----文件管理界面----->" << std::endl;
	std::cout << "1.保存任务至文件" << std::endl;
	std::cout << "2.从文件加载任务" << std::endl;
	std::cout << "3.查看文件中内容" << std::endl;
	std::cout << "4.修改文件的名称" << std::endl;
	std::cout << "5.返回至主界面" << std::endl;
	std::cout << "请输入1-5中的选项：";
}

void todoManager::handleMainmenu() {
	int choice = 0;

	do {
		printMainmenu();
		std::cin >> choice;
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "输入的选项必须为数字，请重试" << std::endl;
			continue;
		}
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		switch (choice) {
		case 1:
			handleAddTask();
			break;
		case 2:
			TodoList->viewTasks();
			break;
		case 3:
			handleDeleteTask();
			break;
		case 4:
			handleFilemenu();
			break;
		case 5:
			TodoList->displayStatic();
			break;
		case 6:
			TodoList->clearAllTasks();
			break;
		case 7:
			std::cout << "欢迎使用，下次再见" << std::endl;
			break;
		default:
			std::cout << "无效选择，请重试" << std::endl;
		}

	} while (choice != 7);
}

void todoManager::handleFilemenu() {
	int choice = 0;

	do {
		printFilemenu();
		std::cin >> choice;
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "输入选项必须为数字，请重试" << std::endl;
			continue;
		}

		switch (choice) {
		case 1:
			handleSavetoFile();
			break;
		case 2:
			handleLoadfromFile();
			break;
		case 3:
			handleViewFilecontent();
			break;
		case 4:
		{
			std::string filename;
			std::cout << "请输入您想要的文件名：";
			std::getline(std::cin, filename);
			TodoList->setFilename(filename);
		}
		break;
		case 5:
			std::cout << "返回主页面..." << std::endl;
			break;
		default:
			std::cout << "请输入正确的选项" << std::endl;
		}

	} while (choice != 5);
}

void todoManager::handleAddTask() {
	std::string task;
	std::cout << "请输入您想要添加的任务：";
	std::getline(std::cin, task);

	if (task.empty()) {
		std::cout << "输入任务不能为空，请重试" << std::endl;
		return;
	}

	TodoList->addTask(task);

	char autosave;
	std::cout << "是否立即保存至文件？输入Y确认";
	std::cin >> autosave;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	if (autosave == 'Y' || autosave == 'y') {
		TodoList->saveToFile();
		std::cout << "任务保存至文件成功" << std::endl;
	}
	else {
		std::cout << "任务添加成功" << std::endl;
	}

}

void todoManager::handleDeleteTask() {
	TodoList->viewTasks();

	int choice = 0;
	std::cout << "请输入您要删除的任务编号：";
	std::cin >> choice;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	if (std::cin.fail()) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "输入的选项必须为数字，请重试" << std::endl;
		return;
	}

	TodoList->deleteTasks(choice);
}

void todoManager::handleSavetoFile() {
	char choice;
	std::cout << "是否保存至默认文件夹?, (y or n)";
	std::cin >> choice;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	if (choice == 'Y' || choice == 'y') {
		TodoList->saveToFile();
		std::cout << "已成功添加至默认文件夹" << std::endl;
		return;
	}
	else {
		std::string custonFilename;
		std::cout << "请输入您要保存的文件地址:";
		std::getline(std::cin, custonFilename);
		TodoList->saveToFile(custonFilename);
	}

}

void todoManager::handleLoadfromFile() {
	char choice;
	std::cout << "是否从默认文件加载任务？ （y or n)";
	std::cin >> choice;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	if (choice == 'Y' || choice == 'y') {
		TodoList->loadFromFile();
		std::cout << "已成功添加至默认文件夹" << std::endl;
		return;
	}
	else {
		std::string custonFilename;
		std::cout << "请输入您要保存的文件地址:";
		std::getline(std::cin, custonFilename);
		TodoList->loadFromFile(custonFilename);
	}
}

void todoManager::handleViewFilecontent()const {
	std::string file_name = TodoList->getFilename();
	std::ifstream inFile(file_name);

	if (!inFile.is_open()) {
		std::cout << "文件不存在或无法打开" << std::endl;
		return;
	}
	else {
		std::cout << "<-----文件内容如下----->" << std::endl;
		std::string task;
		int number = 1;
		while (std::getline(inFile, task)) {
			std::cout << number << ". " << task << std::endl;
			number++;
		}
		inFile.close();
	}
}
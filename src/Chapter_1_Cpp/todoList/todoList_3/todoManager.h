#ifndef TODOMANAGER_H
#define TODOMANAGER_H

#include "todoList.h"
#include <memory>

class todoManager {
public:
	todoManager();
	void run();

private:
	void printMainmenu()const;
	void printFilemenu()const;
	void handleMainmenu();
	void handleFilemenu();
	void handleAddTask();
	void handleDeleteTask();
	void handleSavetoFile();
	void handleLoadfromFile();
	void handleViewFilecontent()const;

	std::unique_ptr<todoList> TodoList;

};

#endif // !TODOMANAGER_H

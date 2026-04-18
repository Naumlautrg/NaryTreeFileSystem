#include <iostream>
#include <windows.h>
#include <chrono>
#include <exception>

#include "File.h"
#include "NaryTree.h"

/* TODO: Switch from vector<std::string> paths to formatted paths (C:/Downloads/OtherDirectory/... etc.)
	for insertion, removal, and lookup */
/* TODO: Link files and directories within the tree to actual files and directories on the system and their metadata */

void demoNary()
{
	const std::chrono::time_point timeNow{ std::chrono::system_clock::now() };
	const std::chrono::year_month_day dateToday{ std::chrono::floor<std::chrono::days>(timeNow) };

	const std::string rootString = "C:";
	File root(rootString, rootString, 0.0, dateToday, dateToday);
	root.setIsFile(FileType::Directory);

	FileSystem fileSystem(root);

	fileSystem.createDirectory({ "Program Files" });

	fileSystem.createDirectory({ "Program Files (x86)" });

	fileSystem.createDirectory({ "Users" });

	fileSystem.createDirectory({ "Users", "Documents" });
	fileSystem.createFile({ "Users", "Documents", "ClassSchedule.docx" });
	fileSystem.createFile({ "Users", "Documents", "randomfile.txt" });

	fileSystem.createDirectory({ "Users", "Downloads" });

	fileSystem.print();

	fileSystem.setSize({ "Users", "Documents", "ClassSchedule.docx" }, 37.0);
	fileSystem.setSize({ "Users", "Documents", "randomfile.txt" }, 30.0);

	std::cout << "\n\n";

	std::cout << "Size of C:/Users/Documents/ClassSchedule.docx = "
		<< fileSystem.calculateSize({ "Users", "Documents", "ClassSchedule.docx" }) << " kB" << "\n";
	std::cout << "Size of C:/Users/Documents = "
		<< fileSystem.calculateSize({ "Users", "Documents" }) << " kB" << "\n";
	std::cout << "Creation date of C:/Users/Documents/ClassSchedule.docx = "
		<< fileSystem.getFileCreatedDate({ "Users", "Documents", "ClassSchedule.docx" }) << "\n";
}

int main()
{
	try {
		SetConsoleOutputCP(CP_UTF8);
		SetConsoleCP(CP_UTF8);

		demoNary();

		return 0;
	}
	catch (const std::exception& e)
	{
		std::cerr << "Ran into an issue: " << e.what() << std::endl;
		return 1;
	}
}
#pragma once

#include <string>
#include <chrono>

/* Project for another time; most ideal implementation in this case involves defining a comparator to work with std::sort */
enum class FileSortingSetting
{
	Name,
	Size,
	DateCreated,
	DateModified,
};

// Explicitly cast this to bool
enum class FileType : bool
{
	File = true,
	Directory = false
};

class File
{
private:
	std::string fileName = "";
	std::string filePath = "";
	double sizeInKb = 0.0;
	/* This will be the UTC time, not the user's local system time zone
		std::chrono::zoned_time provided by C++20 might be an easy fix for this */
	std::chrono::year_month_day dateCreated = std::chrono::year_month_day();
	std::chrono::year_month_day lastDateModified = std::chrono::year_month_day();
	FileType isFile = FileType::Directory;
	
public:
	File() = default;
	File(const std::string& fileName, const std::string& filePath, const double& sizeInKb, 
		const std::chrono::year_month_day& dateCreated, const std::chrono::year_month_day& lastDateModified)
		: fileName(fileName), filePath(filePath), sizeInKb(sizeInKb), 
		dateCreated(dateCreated), lastDateModified(lastDateModified) {}

	/* Getters */

	const std::string& getFileName() const;
	/* A function that gets the file path through traversal inside the FileSystem class would be ideal, but this will work as an interim for now 
		A method within FileSystem to split the formatted path (which will look like C:/Users/Documents/) into seperate strings will also be required */
	const std::string& getFilePath() const;
	const double& getSize() const;
	const std::chrono::year_month_day& getDateCreated() const;
	const std::chrono::year_month_day& getLastDateModified() const;
	const bool getIsFile() const;

	/* Setters */

	void setFileName(const std::string& newValue);
	void setSize(const double& newValue);
	void setDateCreated(const std::chrono::year_month_day& newValue);
	void setLastDateModified(const std::chrono::year_month_day& newValue);
	void setIsFile(FileType newValue);
	//void setSortingSetting(FileSortingSetting newSetting);
};


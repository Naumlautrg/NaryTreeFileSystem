#include "File.h"

const std::string& File::getFileName() const
{
	return fileName;
}

const std::string& File::getFilePath() const
{
	return filePath;
}

const double& File::getSize() const
{
	return sizeInKb;
}

const std::chrono::year_month_day& File::getDateCreated() const
{
	return dateCreated;
}

const std::chrono::year_month_day& File::getLastDateModified() const
{
	return lastDateModified;
}

const bool File::getIsFile() const
{
	return static_cast<bool>(isFile);
}

void File::setFileName(const std::string& newValue)
{
	fileName = newValue;
}

void File::setSize(const double& newValue)
{
	sizeInKb = newValue;
}

void File::setDateCreated(const std::chrono::year_month_day& newValue)
{
	dateCreated = newValue;
}

void File::setLastDateModified(const std::chrono::year_month_day& newValue)
{
	lastDateModified = newValue;
}

void File::setIsFile(FileType newValue)
{
	isFile = newValue;
}

//void File::setSortingSetting(FileSortingSetting newSetting)
//{
//	sortingSetting = newSetting;
//}
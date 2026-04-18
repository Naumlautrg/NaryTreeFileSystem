#include "NaryTree.h"

double FileSystem::calculateSizeRecurs(const NaryNode<std::string, File>* node) const
{
	if (!node) return 0.0;

	/* Return the size of the file 
	   If the node is a directory, we get the total sum of its children instead */
	if (node->data.getIsFile())
		return node->data.getSize();
	else
	{
		double total = 0.0;

		for (const auto& [name, child] : node->children)
		{
			total += calculateSizeRecurs(child.get());
		}

		return total;
	}
}

void FileSystem::createFile(const std::vector<std::string>& path)
{
	auto* node = tree.insert(path);

	std::string storedPath;
	for (int i = 0; i < path.size(); ++i)
	{
		storedPath += "/" + path[i];
	}

	const std::chrono::time_point timeNow{ std::chrono::system_clock::now() };
	const std::chrono::year_month_day dateToday{ std::chrono::floor<std::chrono::days>(timeNow) };

	node->data = File(path[path.size() - 1], storedPath, calculateSize(path), dateToday, dateToday);
	node->data.setIsFile(FileType::File);
}

void FileSystem::createDirectory(const std::vector<std::string>& path)
{
	auto* node = tree.insert(path);

	std::string storedPath;
	for (int i = 0; i < path.size(); ++i)
	{
		storedPath += "/" + path[i];
	}

	const std::chrono::time_point timeNow{ std::chrono::system_clock::now() };
	const std::chrono::year_month_day dateToday{ std::chrono::floor<std::chrono::days>(timeNow) };

	node->data = File(path[path.size() - 1], storedPath, calculateSize(path), dateToday, dateToday);
	node->data.setIsFile(FileType::Directory);
}

void FileSystem::setSize(const std::vector<std::string>& path, const double& newSize)
{
	auto* node = tree.find(path);

	if (!node)
		throw std::out_of_range("Node does not exist");

	node->data.setSize(newSize);
}
double FileSystem::calculateSize(const std::vector<std::string>& path) const
{
	const auto* node = tree.find(path);

	if (!node)
		throw std::out_of_range("Node does not exist");

	return calculateSizeRecurs(node);
}

std::chrono::year_month_day FileSystem::getFileCreatedDate(const std::vector<std::string>& path) const
{
	const auto* node = tree.find(path);

	if (!node)
		throw std::out_of_range("Node does not exist");
	return node->data.getDateCreated();
}

void FileSystem::print()
{
	tree.printTree();
}
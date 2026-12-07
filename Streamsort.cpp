
#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <stdexcept>
#include <algorithm>
#include <iomanip>
#include <cctype>

using namespace std;

// Stores information about each media item.
struct MediaItem
{
    string title;
    string genre;
    int runtimeMinutes;
};

// Removes spaces from the beginning and end of text.
string trim(const string& text)
{
    size_t first = text.find_first_not_of(" \t");

    if (first == string::npos)
        return "";

    size_t last = text.find_last_not_of(" \t");

    return text.substr(first, last - first + 1);
}

// Converts text to lowercase for searching and sorting.
string toLowerCase(const string& text)
{
    string result = text;

    for (char& character : result)
    {
        character = static_cast<char>(
            tolower(static_cast<unsigned char>(character))
        );
    }

    return result;
}

// Validates required text fields.
void validateText(const string& value, const string& field)
{
    if (trim(value).empty())
    {
        throw invalid_argument(field + " cannot be empty.");
    }
}

// Validates media runtime.
void validateRuntime(int runtime)
{
    if (runtime <= 0)
    {
        throw invalid_argument(
            "Runtime must be greater than zero."
        );
    }
}

// Gets a complete line of input.
string getInput(const string& prompt)
{
    string input;

    cout << prompt;
    getline(cin, input);

    return trim(input);
}

// Gets a valid whole number from the user.
int getInteger(const string& prompt)
{
    string input = getInput(prompt);

    try
    {
        size_t position = 0;
        int number = stoi(input, &position);

        if (position != input.length())
        {
            throw invalid_argument("Invalid number.");
        }

        return number;
    }
    catch (const invalid_argument&)
    {
        throw invalid_argument(
            "Please enter a valid whole number."
        );
    }
    catch (const out_of_range&)
    {
        throw invalid_argument("The number is too large.");
    }
}

// Displays one media item.
void displayItem(const MediaItem& item)
{
    cout << "Title: " << item.title << '\n';
    cout << "Genre: " << item.genre << '\n';
    cout << "Runtime: " << item.runtimeMinutes
         << " minutes\n";
}

// Displays the entire catalog.
void displayCatalog(const vector<MediaItem>& catalog)
{
    if (catalog.empty())
    {
        cout << "\nThe catalog is empty.\n";
        return;
    }

    cout << "\n========== STREAMSORT++ CATALOG ==========\n";

    cout << left
         << setw(6) << "No."
         << setw(30) << "Title"
         << setw(20) << "Genre"
         << "Runtime\n";

    cout << string(75, '-') << '\n';

    for (size_t i = 0; i < catalog.size(); i++)
    {
        cout << left
             << setw(6) << i + 1
             << setw(30) << catalog[i].title
             << setw(20) << catalog[i].genre
             << catalog[i].runtimeMinutes
             << " minutes\n";
    }

    cout << "\nTotal titles: " << catalog.size() << '\n';
}

// Adds a new media item.
void addMediaItem(vector<MediaItem>& catalog)
{
    try
    {
        MediaItem item;

        item.title = getInput("\nEnter title: ");
        validateText(item.title, "Title");

        item.genre = getInput("Enter genre/category: ");
        validateText(item.genre, "Genre");

        item.runtimeMinutes =
            getInteger("Enter runtime in minutes: ");

        validateRuntime(item.runtimeMinutes);

        catalog.push_back(item);

        cout << "\nMedia item added successfully!\n";
    }
    catch (const exception& error)
    {
        cout << "\nError: " << error.what() << '\n';
        cout << "The item was not added.\n";
    }
}

// Removes a selected media item.
void removeMediaItem(vector<MediaItem>& catalog)
{
    if (catalog.empty())
    {
        cout << "\nThere are no items to remove.\n";
        return;
    }

    displayCatalog(catalog);

    try
    {
        int selection =
            getInteger("\nEnter item number to remove: ");

        if (selection < 1 ||
            selection > static_cast<int>(catalog.size()))
        {
            throw out_of_range(
                "That item number does not exist."
            );
        }

        string removedTitle = catalog[selection - 1].title;

        catalog.erase(catalog.begin() + selection - 1);

        cout << "\nRemoved " << removedTitle
             << " successfully.\n";
    }
    catch (const exception& error)
    {
        cout << "\nError: " << error.what() << '\n';
    }
}

// Iterative linear search.
// Returns the first matching index or -1.
int findTitleLinear(const vector<MediaItem>& catalog,
                    const string& title)
{
    string target = toLowerCase(trim(title));

    for (size_t i = 0; i < catalog.size(); i++)
    {
        if (toLowerCase(catalog[i].title) == target)
        {
            return static_cast<int>(i);
        }
    }

    return -1;
}

// Recursive search based on the instructor's Part 2.
// Returns the first matching index or -1.
int findTitleRecursive(const vector<MediaItem>& catalog,
                       const string& title,
                       size_t index = 0)
{
    // Base case: reached the end of the catalog.
    if (index >= catalog.size())
    {
        return -1;
    }

    // Check the current item.
    if (toLowerCase(catalog[index].title) ==
        toLowerCase(trim(title)))
    {
        return static_cast<int>(index);
    }

    // Recursive case: search the next item.
    return findTitleRecursive(catalog, title, index + 1);
}

// Manually implemented bubble sort by title.
void sortByTitle(vector<MediaItem>& catalog)
{
    for (size_t i = 0; i < catalog.size(); i++)
    {
        for (size_t j = 0;
             j + 1 < catalog.size() - i; j++)
        {
            if (toLowerCase(catalog[j].title) >
                toLowerCase(catalog[j + 1].title))
            {
                swap(catalog[j], catalog[j + 1]);
            }
        }
    }

    cout << "\nCatalog sorted alphabetically by title.\n";
}

// Manually implemented bubble sort by runtime.
void sortByRuntime(vector<MediaItem>& catalog)
{
    for (size_t i = 0; i < catalog.size(); i++)
    {
        for (size_t j = 0;
             j + 1 < catalog.size() - i; j++)
        {
            if (catalog[j].runtimeMinutes >
                catalog[j + 1].runtimeMinutes)
            {
                swap(catalog[j], catalog[j + 1]);
            }
        }
    }

    cout << "\nCatalog sorted by shortest runtime first.\n";
}

// Binary search by title.
// The catalog must be sorted alphabetically first.
int findTitleBinary(const vector<MediaItem>& catalog,
                    const string& title)
{
    int lower = 0;
    int upper = static_cast<int>(catalog.size()) - 1;

    string target = toLowerCase(trim(title));

    while (lower <= upper)
    {
        int middle = lower + (upper - lower) / 2;

        string middleTitle =
            toLowerCase(catalog[middle].title);

        if (middleTitle == target)
        {
            return middle;
        }
        else if (middleTitle < target)
        {
            lower = middle + 1;
        }
        else
        {
            upper = middle - 1;
        }
    }

    return -1;
}

// Recursive total-runtime calculation from Part 2.
// Uses long long to support larger totals.
long long totalRuntimeRecursive(
    const vector<MediaItem>& catalog,
    size_t index = 0)
{
    // Base case: no more items remain.
    if (index >= catalog.size())
    {
        return 0;
    }

    // Recursive case: current runtime plus remaining runtimes.
    return catalog[index].runtimeMinutes +
           totalRuntimeRecursive(catalog, index + 1);
}

// Displays collection statistics.
void displayStatistics(const vector<MediaItem>& catalog)
{
    if (catalog.empty())
    {
        cout << "\nThe catalog is empty. "
             << "No statistics available.\n";
        return;
    }

    long long totalRuntime =
        totalRuntimeRecursive(catalog);

    double averageRuntime =
        static_cast<double>(totalRuntime) / catalog.size();

    long long hours = totalRuntime / 60;
    long long minutes = totalRuntime % 60;

    size_t shortestIndex = 0;
    size_t longestIndex = 0;

    for (size_t i = 1; i < catalog.size(); i++)
    {
        if (catalog[i].runtimeMinutes <
            catalog[shortestIndex].runtimeMinutes)
        {
            shortestIndex = i;
        }

        if (catalog[i].runtimeMinutes >
            catalog[longestIndex].runtimeMinutes)
        {
            longestIndex = i;
        }
    }

    cout << "\n========== COLLECTION STATISTICS ==========\n";

    cout << "Number of titles: "
         << catalog.size() << '\n';

    cout << "Total runtime: "
         << totalRuntime << " minutes\n";

    cout << "Total time: "
         << hours << " hours and "
         << minutes << " minutes\n";

    cout << fixed << setprecision(2);

    cout << "Average runtime: "
         << averageRuntime << " minutes\n";

    cout << "Shortest title: "
         << catalog[shortestIndex].title
         << " (" << catalog[shortestIndex].runtimeMinutes
         << " minutes)\n";

    cout << "Longest title: "
         << catalog[longestIndex].title
         << " (" << catalog[longestIndex].runtimeMinutes
         << " minutes)\n";
}

// Displays the main menu.
void displayMenu()
{
    cout << "\n========== STREAMSORT++ ==========\n";
    cout << "1. Add a media item\n";
    cout << "2. View catalog\n";
    cout << "3. Remove a media item\n";
    cout << "4. Linear search by title\n";
    cout << "5. Recursive search by title\n";
    cout << "6. Binary search by title\n";
    cout << "7. Sort by title\n";
    cout << "8. Sort by runtime\n";
    cout << "9. Collection statistics\n";
    cout << "0. Exit\n";
    cout << "==================================\n";
}

// Main program.
int main()
{
    vector<MediaItem> catalog;
    bool running = true;

    cout << "Welcome to StreamSort++!\n";
    cout << "Your personal streaming catalog manager.\n";

    while (running)
    {
        displayMenu();

        try
        {
            int choice = getInteger("\nChoose an option: ");

            switch (choice)
            {
                case 1:
                    addMediaItem(catalog);
                    break;

                case 2:
                    displayCatalog(catalog);
                    break;

                case 3:
                    removeMediaItem(catalog);
                    break;

                case 4:
                case 5:
                case 6:
                {
                    if (catalog.empty())
                    {
                        cout << "\nThe catalog is empty.\n";
                        break;
                    }

                    string title =
                        getInput("\nEnter title to find: ");

                    validateText(title, "Search title");

                    int result = -1;

                    if (choice == 4)
                    {
                        result = findTitleLinear(catalog, title);
                    }
                    else if (choice == 5)
                    {
                        result = findTitleRecursive(catalog, title);
                    }
                    else
                    {
                        // Binary search requires alphabetical order.
                        sortByTitle(catalog);

                        result = findTitleBinary(catalog, title);
                    }

                    if (result == -1)
                    {
                        cout << "\nTitle not found.\n";
                    }
                    else
                    {
                        cout << "\nTitle found:\n";

                        cout << "Catalog position: "
                             << result + 1 << '\n';

                        displayItem(catalog[result]);
                    }

                    break;
                }

                case 7:
                    if (catalog.empty())
                    {
                        cout << "\nThe catalog is empty.\n";
                    }
                    else
                    {
                        sortByTitle(catalog);
                        displayCatalog(catalog);
                    }
                    break;

                case 8:
                    if (catalog.empty())
                    {
                        cout << "\nThe catalog is empty.\n";
                    }
                    else
                    {
                        sortByRuntime(catalog);
                        displayCatalog(catalog);
                    }
                    break;

                case 9:
                    displayStatistics(catalog);
                    break;

                case 0:
                    running = false;
                    cout << "\nThank you for using StreamSort++!\n";
                    break;

                default:
                    cout << "\nInvalid choice. "
                         << "Please select an option from 0 to 9.\n";
            }
        }
        catch (const exception& error)
        {
            cout << "\nInput error: " << error.what() << '\n';
        }
    }

    return 0;
}

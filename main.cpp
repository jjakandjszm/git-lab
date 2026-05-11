#include "Rectangle.h"
#include <fstream>



Rectangle::Rectangle() {
    x1 = y1 = x2 = y2 = 0;
    color = RED;
}

Rectangle::Rectangle(int x1, int y1, int x2, int y2) {
    if (x1 >= x2 || y1 >= y2) {
        throw invalid_argument("Invalid rectangle coordinates!");
    }

    this->x1 = x1;
    this->y1 = y1;
    this->x2 = x2;
    this->y2 = y2;

   
    color = static_cast<Color>((x1 + y1 + x2 + y2) % 5);
}

void Rectangle::input() {
    cout << "Enter x1 y1 x2 y2: ";
    cin >> x1 >> y1 >> x2 >> y2;

    if (x1 >= x2 || y1 >= y2) {
        throw invalid_argument("Invalid coordinates!");
    }

    color = static_cast<Color>((x1 + y1 + x2 + y2) % 5);
}

void Rectangle::print() const {
    cout << "Rectangle: (" << x1 << "," << y1 << ") -> ("
        << x2 << "," << y2 << ") | Color: "
        << getColorName() << endl;
}

string Rectangle::getColorName() const {
    switch (color) {
    case RED: return "RED";
    case GREEN: return "GREEN";
    case BLUE: return "BLUE";
    case YELLOW: return "YELLOW";
    case BLACK: return "BLACK";
    default: return "UNKNOWN";
    }
}


Rectangle operator<(const Rectangle& r1, const Rectangle& r2) {
   
    int new_x1 = r2.x1;
    int new_y1 = r2.y1;
    int new_x2 = r1.x2;
    int new_y2 = r1.y2;

    if (new_x1 >= new_x2 || new_y1 >= new_y2) {
        throw invalid_argument("Resulting rectangle is invalid!");
    }

    return Rectangle(new_x1, new_y1, new_x2, new_y2);
}


ostream& operator<<(ostream& out, const Rectangle& r) {
    out << r.x1 << " " << r.y1 << " "
        << r.x2 << " " << r.y2 << " "
        << r.getColorName();
    return out;
}

istream& operator>>(istream& in, Rectangle& r) {
    in >> r.x1 >> r.y1 >> r.x2 >> r.y2;

    if (r.x1 >= r.x2 || r.y1 >= r.y2) {
        throw invalid_argument("Invalid input from file!");
    }

    r.color = static_cast<Color>((r.x1 + r.y1 + r.x2 + r.y2) % 5);
    return in;
}


void showMenu() {
    cout << "\n===== MENU =====\n";
    cout << "1. Show task\n";
    cout << "2. Execute main task\n";
    cout << "3. Save report\n";
    cout << "0. Exit\n";
    cout << "Choose: ";
}

int main() {
    Rectangle r1, r2, result;
    bool taskDone = false;

    int choice;

    do {
        showMenu();
        cin >> choice;

        try {
            switch (choice) {
            case 1:
                cout << "\nTask:\n";
                cout << "Create rectangle using operator <\n";
                cout << "Result uses right-bottom of first\n";
                cout << "and left-top of second rectangle.\n";
                break;

            case 2:
                cout << "\nRectangle 1:\n";
                r1.input();

                cout << "Rectangle 2:\n";
                r2.input();

                result = r1 < r2;

                cout << "\nResult:\n";
                result.print();

                taskDone = true;
                break;

            case 3:
                if (!taskDone) {
                    cout << "You must complete task first!\n";
                    break;
                }

                {
                    ofstream file("report.txt");
                    if (!file) {
                        throw runtime_error("File error!");
                    }

                    file << "Rectangle 1:\n" << r1 << endl;
                    file << "Rectangle 2:\n" << r2 << endl;
                    file << "Result:\n" << result << endl;

                    file.close();
                    cout << "Report saved to report.txt\n";
                }
                break;

            case 0:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
            }
        }
        catch (exception& e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 0);
    cout << "Feature branch!" << endl;

    return 0;
}
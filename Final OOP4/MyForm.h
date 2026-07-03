#include "pch.h"
#pragma once
#include <vector>
#include <string>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

class Shape {
public:
    virtual ~Shape() {}
    virtual double calculateArea() const = 0;
    virtual std::string getName() const = 0;
};

class Circle : public Shape {
    double radius;
public:
    Circle(double r) : radius(r) {}
    double calculateArea() const override { return 3.14159 * radius * radius; }
    std::string getName() const override { return "Circle"; }
};

class MyRectangle : public Shape {
    double width, height;
public:
    MyRectangle(double w, double h) : width(w), height(h) {}
    double calculateArea() const override { return width * height; }
    std::string getName() const override { return "Rectangle"; }
};

class Rhombus : public Shape {
    double d1, d2;
public:
    Rhombus(double diag1, double diag2) : d1(diag1), d2(diag2) {}
    double calculateArea() const override { return (d1 * d2) / 2.0; }
    std::string getName() const override { return "Rhombus"; }
};

class ShapeManager {
public:
    std::vector<Shape*> shapes;
    ~ShapeManager() { for (auto s : shapes) delete s; }
};

namespace Lab4 {
    public ref class MyForm : public Form {
        ShapeManager* manager;
        ListBox^ listBox;
        Button^ btnAdd;

    public:
        MyForm() {
            manager = new ShapeManager();
            this->Size = System::Drawing::Size(300, 300);

            listBox = gcnew ListBox();
            listBox->Location = Point(10, 10);
            listBox->Size = System::Drawing::Size(260, 200);
            this->Controls->Add(listBox);

            btnAdd = gcnew Button();
            btnAdd->Text = "Add Data";
            btnAdd->Location = Point(10, 220);
            btnAdd->Click += gcnew EventHandler(this, &MyForm::OnAddClick);
            this->Controls->Add(btnAdd);
        }

    protected:
        ~MyForm() {
            delete manager;
        }

    private:
        void OnAddClick(Object^ sender, EventArgs^ e) {
            manager->shapes.push_back(new Circle(5));
            manager->shapes.push_back(new MyRectangle(4, 6));
            manager->shapes.push_back(new Rhombus(8, 10));

            listBox->Items->Clear();
            for (auto s : manager->shapes) {
                String^ info = gcnew String(s->getName().c_str()) + ": " + s->calculateArea().ToString();
                listBox->Items->Add(info);
            }
            btnAdd->Enabled = false;
        }
    };
}
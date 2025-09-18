//  RandomFactsQT
//  Copyright (C) 2025 provigz (Vankata453)
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/>.

#include <iostream>

#include "random_facts_widget.hpp"

#include <QApplication>

int main(int argc, char* argv[])
{
  try
  {
    QApplication app(argc, argv);

    RandomFactsWidget widget;
    widget.show();

    return app.exec();
  }
  catch (const std::exception& err)
  {
    std::cerr << "Uncaught exception: " << err.what() << std::endl;
    return 1;
  }
}

#include "Toolbar.h"

Toolbar::Toolbar() : selected{0} {}

int Toolbar::get_selected() const
{
    return selected;
}
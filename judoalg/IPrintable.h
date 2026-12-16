#pragma once

class IPrintable {
public:
    virtual ~IPrintable() = default;

    virtual void showInfo() = 0;
};

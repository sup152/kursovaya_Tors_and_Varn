#ifndef FRAMEGRABBER_H
#define FRAMEGRABBER_H
#include <QString>

class FrameGrabber
{
public:
    static bool grab(const QString &videoPath, double seconds, const QString &outPath);
};

#endif

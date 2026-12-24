// Standalone drawing recorder. Rect drawing deliberately ignores scale, like the engine.
#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>
namespace Sexy {
struct Rect { int mX,mY,mWidth,mHeight; Rect(int x=0,int y=0,int w=0,int h=0):mX(x),mY(y),mWidth(w),mHeight(h){} };
struct Image { int w=0,h=0; virtual ~Image()=default; int GetWidth(){return w;} int GetHeight(){return h;} };
struct Draw { Rect dest,source,clip; bool tinted; int color; };
struct Graphics {
    float mScaleX=1,mScaleY=1,mTransX=0,mTransY=0;
    Rect mClipRect{-10000,-10000,20000,20000};
    bool mColorizeImages=false; int mColor=255;
    std::vector<Draw>* draws=nullptr;
    void ClipRect(const Rect& r){
        int x=std::max(mClipRect.mX,(int)(r.mX+mTransX));
        int y=std::max(mClipRect.mY,(int)(r.mY+mTransY));
        int right=std::min(mClipRect.mX+mClipRect.mWidth,(int)(r.mX+r.mWidth+mTransX));
        int bottom=std::min(mClipRect.mY+mClipRect.mHeight,(int)(r.mY+r.mHeight+mTransY));
        mClipRect=Rect(x,y,std::max(0,right-x),std::max(0,bottom-y));
    }
    void DrawImage(Image*,const Rect& dest,const Rect& source){
        draws->push_back({Rect((int)(dest.mX+mTransX),(int)(dest.mY+mTransY),dest.mWidth,dest.mHeight),source,mClipRect,mColorizeImages,mColor});
    }
};
}

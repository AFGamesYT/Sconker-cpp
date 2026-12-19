#pragma once
#include <cmath>
#include <map>
#include <raylib.h>
#include <vector>

// animation classes
class AnimObject {
    public:
        bool isBasic = true;

        // basic anim
        float current;
        float start;
        float end;

        // spritesheet anim
        int frames;
        int frameWidth;
        int frameHeight;
        bool loop;

        // all anims
        double startTime;
        float length;
        double timePassed;

        AnimObject(float start, float end, float length, float offset)
        {
            this->start = start;
            this->end = end;
            this->length = length;

            startTime = GetTime() - offset;
            timePassed = 0;
        }

        AnimObject(int frames, int frameWidth, int frameHeight, float length, bool loop, float offset)
        {
            isBasic = false;

            this->frames = frames;
            this->frameWidth = frameWidth;
            this->frameHeight = frameHeight;
            this->length = length;
            this->loop = loop;

            startTime = GetTime() - offset;
            timePassed = 0;
        }
};


class AnimHandler {
    std::map<int, AnimObject> playingAnims;

    public:
        float quadraticInOut(int id) {
            AnimObject &anim = playingAnims.at(id);

            if (!anim.isBasic) return 0.0f;

            float t = (GetTime() - anim.startTime) / anim.length;

            float x;
            if (t >= 1) {
                x = 1;
            } else {
                x = (t < 0.5) ? t*t*2 : -1+(4-2*t)*t;
            }

            anim.timePassed = GetTime() - anim.startTime;

            anim.current = anim.start + (anim.end - anim.start) * x;

            return anim.start + (anim.end - anim.start) * x;
        }

        float quadraticIn(int id) {
            AnimObject &anim = playingAnims.at(id);

            if (!anim.isBasic) return 0.0f;

            float t = (GetTime() - anim.startTime) / anim.length;

            float x;
            if (t >= 1) {
                x = 1;
            } else {
                x = t*t;
            }

            anim.timePassed = GetTime() - anim.startTime;

            anim.current = anim.start + (anim.end - anim.start) * x;

            return anim.start + (anim.end - anim.start) * x;
        }

        float quadraticOut(int id) {
            AnimObject &anim = playingAnims.at(id);

            if (!anim.isBasic) return 0.0f;

            float t = (GetTime() - anim.startTime) / anim.length;

            float x;
            if (t >= 1) {
                x = 1;
            } else {
                x = t * (2 - t);
            }

            anim.timePassed = GetTime() - anim.startTime;

            anim.current = anim.start + (anim.end - anim.start) * x;

            return anim.start + (anim.end - anim.start) * x;
        }

        float linear(int id) {
            AnimObject &anim = playingAnims.at(id);

            if (!anim.isBasic) return 0.0f;

            float t = (GetTime() - anim.startTime) / anim.length;

            float x;
            if (t >= 1) {
                x = 1;
            } else {
                x = t;
            }

            anim.timePassed = GetTime() - anim.startTime;

            anim.current = anim.start + (anim.end - anim.start) * x;

            return anim.start + (anim.end - anim.start) * x;
        }

        Rectangle spriteAnim(int id) {
            AnimObject &anim = playingAnims.at(id);

            if (!anim.isBasic) {
                float t = (GetTime() - anim.startTime) / anim.length;

                int i = t*anim.frames;
                if (t >= 1) {
                    if (anim.loop) {
                        t = std::fmod(t, 1);
                    } else {
                        i = anim.frames - 1;
                    }
                }

                anim.timePassed = GetTime() - anim.startTime;

                return Rectangle{(float)i*anim.frameWidth, 0, (float)anim.frameWidth, (float)anim.frameHeight};
            }
        }

        void createAnim(int id, float startV, float endV, float length, float offset = 0.0f) { // create a basic anim | quadratic, linear
            if (playingAnims.count(id) != 1) {
                playingAnims.insert({id, AnimObject(startV, endV, length, offset)});
            }
        }

        void createSpriteAnim(int id, int frameAmount, int frameW, int frameH, float length, bool loop = false, float offset = 0.0f) { // create a spritesheet anim | spriteAnim()
            if (playingAnims.count(id) != 1) {
                playingAnims.insert({id, AnimObject(frameAmount, frameW, frameH, length, loop, offset)});
            }
        }

        void overrideAnim(int id, float startV, float endV, float length, float offset = 0.0f) {
            playingAnims.at(id) = AnimObject(startV, endV, length, offset);
        }

        AnimObject getAnim(int id) {
            return playingAnims.at(id);
        }

        bool animFinished(int id) {
            return playingAnims.at(id).timePassed >= playingAnims.at(id).length;
        }

        void stopAnim(int id) {
            if (playingAnims.count(id) > 0) playingAnims.erase(id);
        }

        void stopAnims(std::vector<int> ids) {
            for (int id : ids) {
                stopAnim(id);
            }
        }
};

// create a global variable for an anim handler
inline AnimHandler animHandler;

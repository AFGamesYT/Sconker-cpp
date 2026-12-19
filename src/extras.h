#pragma once
#include <bits/stdc++.h>
#include "animation_manager.h"

inline std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), tolower);
    return s;
}

inline bool hoveringTexture(Texture2D tex, Vector2 pos, float scale) {
    Vector2 mouse = GetMousePosition();

    return !(mouse.x < pos.x || mouse.y < pos.y ||
             mouse.x > pos.x + tex.width * scale ||
             mouse.y > pos.y + tex.height * scale);
}

inline float clamp(float num, float limitA, float limitB) {
    if (num >= limitA && num <= limitB) {
        return num;
    }
    if (num < limitA) {
        return limitA;
    }
    if (num > limitB) {
        return limitB;
    }
    return num;
}

inline void drawButton(AnimHandler& animHandler, int id, Texture2D texture, Vector2 buttonPos, float startScale, float endScale, float length)
{
    bool isHovering = hoveringTexture(texture, buttonPos, startScale);

    static std::unordered_map<int, bool> wasHovering;

    animHandler.createAnim(id, startScale, startScale, length);

    float animLen = clamp(length - animHandler.getAnim(id).timePassed, 0, length);
    animLen = length - animLen;

    if (isHovering && !wasHovering[id]) {
        animHandler.overrideAnim(
            id,
            animHandler.getAnim(id).current,
            endScale,
            animLen
        );
    }

    if (!isHovering && wasHovering[id]) {
        animHandler.overrideAnim(
            id,
            animHandler.getAnim(id).current,
            startScale,
            animLen
        );
    }

    float scale = animHandler.quadraticInOut(id);

    wasHovering[id] = isHovering;

    buttonPos.x -= (scale * texture.width - startScale * texture.width) / 2;
    buttonPos.y -= (scale * texture.height - startScale * texture.height) / 2;

    DrawTextureEx(
        texture,
        buttonPos,
        0.0f,
        scale,
        WHITE
    );
}
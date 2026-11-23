#ifndef RP_HEALTH_BODY_MANAGER_H
#define RP_HEALTH_BODY_MANAGER_H

//! TODO: Way more to add! No class variables, thankfully
/**
 * @~english @brief Class that manages the Mii characters' clothes and bodies.
 * @~japanese @brief Miiキャラクターの服と体を管理するクラス。
 */
class RPHealthBodyManager {
public:
    RPHealthBodyManager();

    virtual int GetTwentyFour();
    virtual int GetFriendClothesIndexRange();

private:
    virtual ~RPHealthBodyManager();
};

#endif

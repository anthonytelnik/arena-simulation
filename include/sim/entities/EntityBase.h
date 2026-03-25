/**
 * @file EntityBase.h
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef ENTITY_BASE_H_
#define ENTITY_BASE_H_

#include "core/IEntity.h"
#include "sim/Vector3.h"
#include "sim/motions/IMotion.h"

/**
 * @brief EntityBase is a base class that has basic functionality that is shared across entities.  
 */
class EntityBase : public IEntity {
 public:
  /** 
   * @brief Default constructor.
   */
  EntityBase();

  /**
   * Enables polymorphic destructors.
   */
  virtual ~EntityBase() {}

  /**
   * @brief Gets the name.
   */ 
  virtual const std::string& GetName() const { return name; }

  /**
   * @brief Gets the unique entity id.
   */
  virtual int GetId() const { return id; }

  /**
   * @brief Gets the entity's position.
   */
  virtual const double* GetPosition() const { return pos.GetArray(); }

  /** 
   * @brief Gets the entity's position as a Vector3.
   */
  const Vector3 GetPositionVec() const { return pos; }

  /**
   * @brief Gets the entity's direction as a unit vector with 3 components.
   */
  virtual const double* GetDirection() const { return dir.GetArray(); }
 
  /** 
   * @brief Gets the entity's position as a Vector3.
   */
  const Vector3 GetDirectionVec() const { return dir; }

  /**
   * @brief Gets the entitiy's current speed.
   */
  virtual double GetSpeed() const { return speed; }

  /**
   * @brief Gets the entitiy's radius.
   */
  virtual double GetRadius() const { return radius; }

  /**
   * @brief Updates the entity's motion based on a timestep.
   * @param dt A delta timestep from the last update.
   */
  virtual void Update(double dt);
  
  /**
   * @brief Returns information about the specific C++ type of entity.
   * This is used to efficiently check types rather than dynamic casting.
   */
  const std::type_info& GetType() const { return *type; }

  /**
   * @brief Sets the entity's motion behavior.
   */
  void SetMotion(IMotion* motion) { 
    entityMotion = motion;
  }

  /**
   * @brief Returns information about the specific Motion type of the entity.
   */
  const IMotion* GetMotion() const { return entityMotion; }

 protected:
  template <typename T>
  void SetType(const std::string& typeName, T* currentObject) {
    static const std::type_info& type = typeid(T);
    this->type = &type;
    this->typeName = typeName;
    this->currentObject = this;
    this->name = typeName + " " + std::to_string(id);
  }

  void SetMotion(IMotion* nextMotion);

  template <typename T>
  void SetType(const std::string& typeName) {
    static const std::type_info& type = typeid(T);
    this->type = &type;
    this->typeName = typeName;
    this->currentObject = currentObject;
    this->name = typeName + " " + std::to_string(id);
  }
  virtual const std::string& GetTypeName() const { return typeName; }

  IEntity* GetInstance() { return currentObject; }

 private:
  int id;
  const std::type_info* type;
  std::string typeName;
  IEntity* currentObject;

 protected:
  std::string name;
  Vector3 pos;
  Vector3 dir;
  double speed;
  double radius;

 private:
  int id;
  const std::type_info* type;
  std::string typeName;
  IMotion* entityMotion;

};

#endif

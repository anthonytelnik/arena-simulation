/**
 * @file EntityBase.h
 * @brief Base class implementation for all simulation entities.
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef ENTITY_BASE_H_
#define ENTITY_BASE_H_

#include "core/IEntity.h"
#include "sim/Vector3.h"

/**
 * @brief Base class that provides common functionality for all entities.
 * 
 * EntityBase implements shared properties such as position, direction,
 * speed, and identification.
 */
class EntityBase : public IEntity {
 public:
  /** 
   * @brief Default constructor.
   */
  EntityBase();

  /**
   * @brief Enables polymorphic destructors.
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
   * @brief Updates the entity based on a timestep.
   * @param dt A delta timestep from the last update.
   */
  virtual void Update(double dt) {}
  
  /**
   * @brief Returns information about the specific C++ type of entity.
   * This is used to efficiently check types rather than dynamic casting.
   */
  const std::type_info& GetType() const { return *type; }

 protected:
  template <typename T>
  void SetType(const std::string& typeName) {
    static const std::type_info& type = typeid(T);
    this->type = &type;
    this->typeName = typeName;
    this->name = typeName + " " + std::to_string(id);
  }

  virtual const std::string& GetTypeName() const { return typeName; }

 private:
  int id;
  const std::type_info* type;
  std::string typeName;

 protected:
  std::string name;
  Vector3 pos;
  Vector3 dir;
  double speed;
  double radius;
};

#endif
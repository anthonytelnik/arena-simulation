#ifndef PREDATOR_H_
#define PREDATOR_H_

#include "EntityBase.h"
#include "Robot.h"
#include "sim/SimulationModel.h"
#include "sim/motions/BraitenbergMotion.h"
#include "sim/motions/CompositeMotion.h"
#include "sim/motions/InverseWeightedMotion.h"
// #include "sim/motions/SwitchWeightedMotion.h"
#include "sim/motions/IMotion.h"

/**
 * @brief Defines a predator robot that can disguise itself as other entities
 * and attack prey.
 */
class Predator : public Robot {
 public:
  /**
   * @brief Initialize the predator with motion behavior and a reference to the
   * simulation model.
   * @param pos Initial position of the predator.
   * @param dir Initial direction of the predator.
   * @param radius Radius of the predator.
   * @param motion Motion behavior of the predator.
   * @param sim Reference to the simulation model for accessing other entities.
   */
  Predator(Vector3 pos, Vector3 dir, double radius, IMotion* motion,
           double capacity, const SimulationModel* sim);
  ~Predator() = default;

  /**
   * @brief Disguise the predator as another entity type with the given
   * arguments.
   * @param T The type of entity to disguise as.
   *
   * @note Upon the first call to Disguise, this function captures the
   * template's environment T through an anonymous function, which is assigned
   * to redisguise_. redisguise_ then acts like Disguise<T>, but without the
   * need to pass in a type.
   */
  template <typename T>
  void Disguise() {
    SetType<T>(typeid(T).name());
    SetDisguised(true);
    redisguise_ = [this] {
      SetType<T>(typeid(T).name());
      SetDisguised(true);
    };
  }

  void SetDisguised(bool val) { disguised_ = val; }

  /**
   * @brief Update a robot over time and handle interactions with other Robots.
   * @param dt A time delta since the last call to Update.
   */
  void Update(double dt) override;

  /**
   * @brief Take the remaining energy from a target Robot entity.
   * @param prey A pointer to a Robot entity.
   */
  void StealEnergy(Robot* prey, double dt);

  /**
   * @brief Reveal the predator's actual type by setting its type to Predator.
   */
  void RevealPredator() {
    SetType<Predator>("predator");
    SetDisguised(false);
  }

  /**
   * @brief Return if the predator has an aggression motion.
   */
  bool HasAggressionMotion(IMotion* motion) const;

  bool IsDisguised() { return disguised_; }

 private:
  bool isAggressive_;
  bool disguised_;
  std::function<void()> redisguise_;
};

#endif
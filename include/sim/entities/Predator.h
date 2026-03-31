#ifndef PREDATOR_H_
#define PREDATOR_H_

#include "EntityBase.h"
#include "Robot.h"
#include "sim/SimulationModel.h"
#include "sim/motions/BraitenbergMotion.h"
#include "sim/motions/CompositeMotion.h"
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
           SimulationModel* sim)
      : Robot(pos, dir, radius, motion), sim(sim) {}
  ~Predator() = default;

  /**
   * @brief Disguise the predator as another entity type with the given
   * arguments.
   * @param T The type of entity to disguise as.
   */
  template <typename T>
  void Disguise() {
    SetType<T>(typeid(T).name());
  }

  void Attack();

  void StealEnergy(Robot* prey);

  /**
   * @brief Reveal the predator's actual type by setting its type to Predator.
   */
  void RevealPredator() { SetType<Predator>("predator"); }

  bool HasAggressionMotion(IMotion* motion) const;

 private:
  SimulationModel* sim;
};

#endif
import numpy
import kalman_ext as kext


def main():
    sim = kext.Simulator(0.1, 0.0, 60.0, 2.0, 8.0)
    filter = kext.KalmanFilter(0.1, 0.0, 60.0, 2.0, 8.0, 100.0, 25.0)
    for i in range(500):
        measurement = sim.step()
        print("Current iteration: ", i)
        print("True position: ", measurement.truePosition)
        print("True velocity: ", measurement.trueVelocity)
        print("Noisy measurement: ", measurement.noisyPosition)

        filter.predictState()
        filter.updateSystem(measurement.noisyPosition)
        state = filter.getCurrentState()

        print("Filtered state: ", state)

if __name__ == "__main__":
    main()

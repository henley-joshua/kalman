import kalman_ext as kext
import matplotlib.pyplot as plt
import numpy as np

plt.style.use("tableau-colorblind10")

def plotSimple(timeArr, truePositionArr, noisyPositionArr, filteredArr):
    fig, ax = plt.subplots(figsize=(6, 4), layout="constrained")
    ax.plot(timeArr, truePositionArr, color="black", label="True Position")
    ax.plot(timeArr, noisyPositionArr, color="blue", label="Measured Position")
    ax.plot(timeArr, filteredArr, color="green", label="Filtered Position")
    ax.set_xlabel("Time (s)")
    ax.set_ylabel("Position (m)")
    ax.set_title("Linear Kalman Filter Comparison")
    ax.legend()
    fig.savefig("kalman_filter.svg", dpi=150)

def plotError(timeArr, noisyErr, filteredErr):
    n = np.arange(1, len(timeArr) + 1)
    fig, ax = plt.subplots(figsize=(6, 4), layout="constrained")
    ax.plot(timeArr, np.sqrt(np.cumsum(noisyErr**2) / n), "-", color="blue", label="Measurement RMSE")
    ax.plot(timeArr, np.sqrt(np.cumsum(filteredErr**2) / n), "-", color="green", label="Filtered RMSE")
    ax.set_xlabel("Time (s)")
    ax.set_ylabel("Running RMSE (m)")
    ax.set_title("Linear Kalman Filter Error Comparison")
    ax.legend()
    fig.savefig("kalman_filter_error.svg", dpi=150)


def main():
    sim = kext.Simulator(0.1, 0.0, 60.0, 2.0, 20.0)
    kalmanFilter = kext.KalmanFilter(0.1, 0.0, 60.0, 2.0, 20.0, 100.0, 25.0)

    times = []
    truePositions = []
    noisyPositions = []
    filteredPositions = []

    noisyErrors = []
    filteredErrors = []
    for i in range(25):
        measurement = sim.step()
        kalmanFilter.predictState()
        kalmanFilter.updateSystem(measurement.noisyPosition)
        state = kalmanFilter.getCurrentState()

        noisyError = measurement.noisyPosition - measurement.truePosition;
        filteredError = state[0] - measurement.truePosition;

        times.append(i * 0.1)
        truePositions.append(measurement.truePosition)
        noisyPositions.append(measurement.noisyPosition)
        filteredPositions.append(state[0])
        noisyErrors.append(noisyError)
        filteredErrors.append(filteredError)


    timeArr = np.array(times)
    truePositionArr = np.array(truePositions)
    noisyPositionArr = np.array(noisyPositions)
    filteredArr = np.array(filteredPositions)
    noisyErr = np.array(noisyErrors)
    filteredErr = np.array(filteredErrors)

    plotSimple(timeArr, truePositionArr, noisyPositionArr, filteredArr)
    plotError(timeArr, noisyErr, filteredErr)

if __name__ == "__main__":
    main()

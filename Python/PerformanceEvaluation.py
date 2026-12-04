# Parameters
startSlot = 1
endSlot = 58

# ---------------------------------------------------------
# Reading the source data

Source = {}
Action = {}

with open('Source.txt', 'r') as file:
    for line in file:
        data = line.split()

        t = int(data[1])
        X = int(data[3])
        a = int(data[5])

        Source[t] = X
        Action[t] = a

# ---------------------------------------------------------
# Reading the receiver data

Receiver = {}

with open('Receiver.txt', 'r') as file:
    for line in file:
        data = line.split()

        t = int(data[2])
        Xreceived = int(data[4])

        Receiver[t] = Xreceived

# ---------------------------------------------------------
# Performance evaluation

Xhat = -1
TotalError = 0
TotalTransmission = 0
TotalReception = 0
N = 0

for t in range(startSlot, endSlot + 1):

    if t in Receiver:
        Xhat = Receiver[t]
        TotalReception = TotalReception + 1

    if Xhat == -1:
        raise ValueError('Initial estimate is unknown')

    error = abs(Source[t] - Xhat)

    TotalError = TotalError + error
    TotalTransmission = TotalTransmission + Action[t]

    N = N + 1

# ---------------------------------------------------------
# Average performance

AverageError = TotalError / N
AverageTransmission = TotalTransmission / N
PDR = TotalReception / TotalTransmission

print('Number of slots:', N)
print('Total error:', TotalError)
print('Total transmissions:', TotalTransmission)
print('Total receptions:', TotalReception)

print('Average error:', AverageError)
print('Average transmission rate:', AverageTransmission)
print('Packet delivery ratio:', PDR)

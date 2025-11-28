#include <iostream>
#include <string>

using namespace std;

const int MAX_SLOTS = 10;
const int MAX_DOCTORS = 10;
const int MAX_PATIENTS = 20;

class AvailableSlot {
private:
    string time;
    bool booked;

public:
    AvailableSlot() {
        time = "";
        booked = false;
    }

    void setTime(const string &t) {
        time = t;
        booked = false;
    }

    string getTime() const {
        return time;
    }

    bool isBooked() const {
        return booked;
    }

    void book() {
        booked = true;
    }

    void free() {
        booked = false;
    }

    bool isEmpty() const {
        return time == "";
    }
};

class Doctor {
private:
    string name;
    int age;
    string specialization;
    AvailableSlot slots[MAX_SLOTS];
    int slotCount;

public:
    Doctor() {
        name = "";
        age = 0;
        specialization = "spec";
    }

    Doctor(const string &n, int a, const string &spec) {
        name = n;
        age = a;
        specialization = spec;
    }

    void setDoctor(const string &n, int a, const string &spec) {
        name = n;
        age = a;
        specialization = spec;
    }

    string getName() const {
        return name;
    }

    string getSpecialization() const {
        return specialization;
    }

    void addSlot(const string &time) {
        if (slotCount < MAX_SLOTS) {
            slots[slotCount].setTime(time);
            slotCount++;
        }
    }

    void showSlots() const {
        if (slotCount == 0) {
            cout << "  No available slots.\n";
            return;
        }

        for (int i = 0; i < slotCount; i++) {
            cout << "  [" << i << "] " << slots[i].getTime() << " ";
            if (slots[i].isBooked()) cout << "(booked)\n";
            else cout << "(free)\n";
        }
    }

    int getSlotCount() const {
        return slotCount;
    }

    AvailableSlot* getSlot(int index) {
        if (index >= 0 && index < slotCount)
            return &slots[index];
        return nullptr;
    }
};

class Patient {
private:
    string name;
    int age;
    string symptoms;
    int bookedDoctorIndex;
    int bookedSlotIndex;

public:
    Patient() {
        name = "";
        age = 0;
        symptoms = "";
        bookedDoctorIndex = -1;
        bookedSlotIndex = -1;
    }

    void setPatient(const string &n, int a, const string &s) {
        name = n;
        age = a;
        symptoms = s;
    }

    string getName() const {
        return name;
    }

    bool hasAppointment() const {
        return bookedDoctorIndex != -1 && bookedSlotIndex != -1;
    }

    int getDoctorIndex() const {
        return bookedDoctorIndex;
    }

    int getSlotIndex() const {
        return bookedSlotIndex;
    }

    void bookAppointment(int doctorIndex, int slotIndex) {
        bookedDoctorIndex = doctorIndex;
        bookedSlotIndex = slotIndex;
    }

    void showDetails() const {
        cout << "Patient: " << name
             << ", Age: " << age
             << ", Symptoms: " << symptoms << "\n";

        if (hasAppointment()) {
            cout << "  Appointment: doctor index "
                 << bookedDoctorIndex
                 << ", slot index "
                 << bookedSlotIndex << "\n";
        } else {
            cout << "  No appointment booked.\n";
        }
    }
};

class Hospital {
private:
    string name;
    string address;
    Doctor doctors[MAX_DOCTORS];
    int doctorCount;

public:
    Hospital() {
        name = "";
        address = "";
        doctorCount = 0;
    }

    void setHospital(const string &n, const string &addr) {
        name = n;
        address = addr;
    }

    void addDoctor(const Doctor &d) {
        if (doctorCount < MAX_DOCTORS) {
            doctors[doctorCount] = d;
            doctorCount++;
        }
    }

    void showDoctors() const {
        if (doctorCount == 0) {
            cout << "No doctors available.\n";
            return;
        }

        cout << "Doctors at " << name << " (" << address << "):\n";
        for (int i = 0; i < doctorCount; i++) {
            cout << "[" << i << "] "
                 << doctors[i].getName()
                 << " - " << doctors[i].getSpecialization()
                 << "\n";
        }
    }

    int getDoctorCount() const {
        return doctorCount;
    }

    Doctor* getDoctor(int index) {
        if (index >= 0 && index < doctorCount)
            return &doctors[index];
        return nullptr;
    }

    // returns first matching doctor
    int findDoctorBySpecialization(const string &spec) const {
        for (int i = 0; i < doctorCount; i++)
            if (doctors[i].getSpecialization() == spec)
                return i;
        return -1;
    }
};

void seedData(Hospital &hospital) {
    hospital.setHospital("Healthy Life Clinic", "123 Main Street");

    Doctor d1("Dr. Manzoor", 199, "Computer Science");
    d1.addSlot("10:00");
    d1.addSlot("11:30");
    d1.addSlot("14:00");

    // Doctor d2;
    // d2.setDoctor("Dr. Sara", 40, "Neurologist");
    // d2.addSlot("09:00");
    // d2.addSlot("13:00");

    // Doctor d3;
    // d3.setDoctor("Dr. Ali", 30, "General");
    // d3.addSlot("15:00");
    // d3.addSlot("16:30");
    
    hospital.addDoctor(d1);
    // hospital.addDoctor(d2);
    // hospital.addDoctor(d3);
}

void showMenu() {
    cout << "\n=== Hospital Appointment System ===\n";
    cout << "1. Show doctors and slots\n";
    cout << "2. Register patient + book appointment\n";
    cout << "3. Show all patients\n";
    cout << "0. Exit\n";
    cout << "Choose: ";
}

int main() {
    Hospital hospital;
    seedData(hospital);

    Patient patients[MAX_PATIENTS];
    int patientCount = 0;

    int choice;

    while (true) {
        showMenu();
        cin >> choice;

        if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        }

        if (choice == 1) {
            hospital.showDoctors();
            cout << "\n";

            for (int i = 0; i < hospital.getDoctorCount(); i++) {
                Doctor *d = hospital.getDoctor(i);
                cout << "Doctor [" << i << "] " << d->getName()
                     << " (" << d->getSpecialization() << ") slots:\n";
                d->showSlots();
                cout << "\n";
            }
        }

        else if (choice == 2) {
            if (patientCount >= MAX_PATIENTS) {
                cout << "Patient list is full.\n";
                continue;
            }

            string pname, psym, spec;
            int page;

            cout << "Enter patient name: ";
            cin >> pname;

            cout << "Enter age: ";
            cin >> page;

            cout << "Enter symptoms (one word): ";
            cin >> psym;

            Patient p;
            p.setPatient(pname, page, psym);

            cout << "Desired specialization (e.g. Cardiologist): ";
            cin >> spec;

            int docIndex = hospital.findDoctorBySpecialization(spec);
            if (docIndex == -1) {
                cout << "No doctor with that specialization.\n";
                patients[patientCount++] = p;
                continue;
            }

            Doctor *d = hospital.getDoctor(docIndex);
            cout << "Doctor found: " << d->getName() << "\n";
            d->showSlots();

            int slotIndex;
            cout << "Choose slot index: ";
            cin >> slotIndex;

            if (slotIndex < 0 || slotIndex >= d->getSlotCount()) {
                cout << "Invalid slot.\n";
                patients[patientCount++] = p;
                continue;
            }

            AvailableSlot *slot = d->getSlot(slotIndex);
            if (slot->isBooked()) {
                cout << "Slot already booked.\n";
                patients[patientCount++] = p;
                continue;
            }

            slot->book();
            p.bookAppointment(docIndex, slotIndex);

            cout << "Appointment booked with "
                 << d->getName()
                 << " at " << slot->getTime() << "\n";

            patients[patientCount++] = p;
        }

        else if (choice == 3) {
            if (patientCount == 0) {
                cout << "No patients yet.\n";
            } else {
                for (int i = 0; i < patientCount; i++) {
                    patients[i].showDetails();
                    if (patients[i].hasAppointment()) {
                        int dIndex = patients[i].getDoctorIndex();
                        int sIndex = patients[i].getSlotIndex();

                        Doctor *d = hospital.getDoctor(dIndex);
                        AvailableSlot *slot = d->getSlot(sIndex);

                        cout << "  Appointment: "
                             << d->getName()
                             << " at " << slot->getTime() << "\n";
                    }
                    cout << "\n";
                }
            }
        }

        else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}

#include"RouteWise.h"

int main()
{
	RouteWise System;
	int choice = 0;

	while (choice != 18)
	{
		printMenu();
		choice = readIntRange("Enter choice: ", 1, 19);
		if (cin.eof())
		{
			choice = 18;
		}
		cout << endl;

		if (choice == 1)
		{
			System.registerCustomer();
		}
		else if (choice == 2)
		{
			System.registerParcel();
		}
		else if (choice == 3)
		{
			System.searchParcel();
		}
		else if (choice == 4)
		{
			System.addNormalRequest();
		}
		else if (choice == 5)
		{
			System.addUrgentRequest();
		}
		else if (choice == 6)
		{
			System.processNextDelivery();
		}
		else if (choice == 7)
		{
			System.markDelivered();
		}
		else if (choice == 8)
		{
			System.undoLastOperation();
		}
		else if (choice == 9)
		{
			System.displayPendingDeliveries();
		}
		else if (choice == 10)
		{
			System.displayParcelRecords();
		}
		else if (choice == 11)
		{
			System.networkMenu();
		}
		else if (choice == 12)
		{
			System.networkTraversal(true);
		}
		else if (choice == 13)
		{
			System.networkTraversal(false);
		}
		else if (choice == 14)
		{
			System.findShortestRoute();
		}
		else if (choice == 15)
		{
			System.generateMST();
		}
		else if (choice == 16)
		{
			System.compareBSTandAVL();
		}
		else if (choice == 17)
		{
			System.displayStatistics();
		}
		else if (choice == 19)
		{
			System.loadDemoData();
		}
	}

	cout << "Goodbye!" << endl;

	cout << endl;
	system("pause");
	return 0;
}
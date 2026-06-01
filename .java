import java.util.Scanner;
import java.util.Date;
import java.text.SimpleDateFormat;

class Webpage {
    String url;
    Date timestamp;
    Webpage prev;
    Webpage next;
    int visitCount;

    Webpage(String url) {
        this.url = url;
        this.timestamp = new Date();
        this.prev = null;
        this.next = null;
        this.visitCount = 1;
    }
}

class BrowserHistory {
    static Webpage history = null;
m
    
    static void addWebpage(String url) {
        Webpage current = history;
        while (current != null) {
            if (current.url.equals(url)) {
                current.visitCount++;
                current.timestamp = new Date();  
                return;
            }
            current = current.next;
        }

        
        Webpage newPage = new Webpage(url);
        newPage.next = history;
        if (history != null) {
            history.prev = newPage;
        }
        history = newPage;
    }

    
    static void displayHistory() {
        Webpage current = history;
        SimpleDateFormat sdf = new SimpleDateFormat("EEE, d MMM yyyy HH:mm:ss");
        while (current != null) {
            System.out.println("URL: " + current.url + ", Timestamp: " + sdf.format(current.timestamp));
            current = current.next;
        }
    }

    
    static void deleteWebpage(String url) {
        Webpage current = history;
        while (current != null) {
            if (current.url.equals(url)) {
                if (current.prev != null) {
                    current.prev.next = current.next;
                } else {
                    history = current.next;
                }
                if (current.next != null) {
                    current.next.prev = current.prev;
                }
                System.out.println("Deleted: " + url);
                return;
            }
            current = current.next;
        }
        System.out.println("URL not found in history.");
    }

    
    static void clearHistory() {
        history = null;
        System.out.println("History cleared.");
    }

    
    static int getVisitCount(String url) {
        Webpage current = history;
        int count = 0;
        while (current != null) {
            if (current.url.equals(url)) {
                count = current.visitCount;
                break;
            }
            current = current.next;
        }
        return count;
    }

    // Convert linked list to an array
    static Webpage[] toArray() {
        int size = 0;
        Webpage current = history;
        while (current != null) {
            size++;
            current = current.next;
        }

        Webpage[] arr = new Webpage[size];
        current = history;
        for (int i = 0; i < size; i++) {
            arr[i] = current;
            current = current.next;
        }
        return arr;
    }

    
    static void quickSort(Webpage[] arr, int low, int high) {
        if (low < high) {
            int pi = partition(arr, low, high);
            quickSort(arr, low, pi - 1);
            quickSort(arr, pi + 1, high);
        }
    }

    
    static int partition(Webpage[] arr, int low, int high) {
        int pivot = arr[high].visitCount;
        int i = (low - 1);
        for (int j = low; j < high; j++) {
            if (arr[j].visitCount >= pivot) {  
                i++;
                Webpage temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        Webpage temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        return i + 1;
    }

    
    static void displayMostVisited() {
        Webpage[] arr = toArray();
        quickSort(arr, 0, arr.length - 1);
        System.out.println("Most Visited Websites (Descending Order):");
        for (Webpage page : arr) {
            System.out.println("URL: " + page.url);
        }
    }

    
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        int choice;
        String input;

        while (true) {
            System.out.println("\n1. Enter URL to add to history.");
            System.out.println("2. Display browsing history.");
            System.out.println("3. Enter URL to delete history.");
            System.out.println("4. Clear history.");
            System.out.println("5. Check visit count for a URL.");
            System.out.println("6. Display most visited websites.");
            System.out.println("7. Exit.");
            System.out.print("Enter your choice: ");

            choice = scanner.nextInt();
            scanner.nextLine();

            switch (choice) {
                case 1:
                    System.out.print("Enter URL to add to browser history: ");
                    input = scanner.nextLine();
                    addWebpage(input);
                    break;
                case 2:
                    System.out.println("Browsing History:");
                    displayHistory();
                    break;
                case 3:
                    System.out.print("Enter a URL to delete from history: ");
                    input = scanner.nextLine();
                    deleteWebpage(input);
                    break;
                case 4:
                    clearHistory();
                    break;
                case 5:
                    System.out.print("Enter URL to check visit count: ");
                    input = scanner.nextLine();
                    int count = getVisitCount(input);
                    System.out.println("Visit count for " + input + ": " + count);
                    break;
                case 6:
                    displayMostVisited();
                    break;
                case 7:
                    System.exit(0);
                default:
                    System.out.println("Invalid choice. Please try again.");
            }
        }
    }
}

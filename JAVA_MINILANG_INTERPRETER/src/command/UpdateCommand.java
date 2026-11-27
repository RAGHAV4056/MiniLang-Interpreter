package command;
import java.util.TreeMap;
import model.Variable;
import validation.Validatable;
import validation.IntegerValidator;
import validation.FloatValidator;
import validation.BooleanValidator;
import exception.InterpreterException;
public class UpdateCommand extends Command
	{private String variable;
     private String newValue;
     public UpdateCommand(String v, String val)
     	{variable = v;
         newValue = val;}
    public void execute(TreeMap<String, Variable> variables) throws InterpreterException
    	{if(!variables.containsKey(variable))
            {throw new InterpreterException("Variable Not Found");}
         Variable obj = variables.get(variable);
         try
         	{if(obj.datatype.equals("int"))
         		{Validatable validator = new IntegerValidator();
                 if(!validator.validate(newValue))
                    {throw new InterpreterException("Invalid Integer Value");}
                 obj.value = Integer.parseInt(newValue);}
             else if(obj.datatype.equals("float"))
             	{Validatable validator = new FloatValidator();
                 if(!validator.validate(newValue))
                    {throw new InterpreterException("Invalid Float Value");}
                 obj.value = Float.parseFloat(newValue);}
             else if(obj.datatype.equals("bool"))
             	{Validatable validator = new BooleanValidator();
                 if(!validator.validate(newValue))
                    {throw new InterpreterException("Invalid Boolean Value");}
                 obj.value = Boolean.parseBoolean(newValue);}
             else
                obj.value = newValue;}
        catch(NumberFormatException e)
         	{throw new InterpreterException("Invalid Value");}
        System.out.println(variable + " Updated Successfully");}}